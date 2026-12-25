/*
 * LRU cache is similar to the design of inode and buffer caches
 * in kernel -- double-linked dummy-head hash table intertwined with 
 * double-linked dummy-head free LRU list
 */
struct buf {
	int key;
	int val;
	struct buf *lru_prev, *lru_next;
	struct buf *hash_prev, *hash_next;
};

#define MAX_PERQUE      3

typedef struct {
	/* hash table with buffers */
	struct buf *htab;
	int nq;	 /* number of hash queues */
	int nmax;       /* capacity */
	int nbuf;       /* <= nmax */
	/* LRU list */
	struct buf lru_head;
} LRUCache;

LRUCache *lRUCacheCreate(int capacity)
{
	LRUCache *cache = malloc(sizeof(*cache));
	cache->nmax = capacity;
	cache->nbuf = 0;
	cache->nq = (capacity + MAX_PERQUE - 1) / MAX_PERQUE;
	cache->htab = calloc(cache->nq, sizeof(struct buf));
	for (int i = 0; i < cache->nq; i++) {
		struct buf *q = &cache->htab[i];
		q->hash_prev = q;
		q->hash_next = q;
	}
	struct buf *lru = &cache->lru_head;
	lru->lru_next = lru;
	lru->lru_prev = lru;
	return cache;
}

/* NOTE: LRU list links are init to itself, they are set in update_buf */
static struct buf *buf_insert(LRUCache *cache, int key, int val)
{
	struct buf *bp = malloc(sizeof(*bp));
	bp->key = key;
	bp->val = val;
	bp->lru_prev = bp;
	bp->lru_next = bp;
	struct buf *q = &cache->htab[key % cache->nq];
	bp->hash_prev = q;
	bp->hash_next = q->hash_next;
	q->hash_next->hash_prev = bp;
	q->hash_next = bp;
	cache->nbuf++;
	return bp;
}

static void buf_update(LRUCache *cache, struct buf *bp)
{
	/* remove from whatever prev pos in LRU */
	bp->lru_prev->lru_next = bp->lru_next;
	bp->lru_next->lru_prev = bp->lru_prev;
	/* put to tail in LRU */
	struct buf *lru = &cache->lru_head;
	bp->lru_next = lru;
	bp->lru_prev = lru->lru_prev;
	lru->lru_prev->lru_next = bp;
	lru->lru_prev = bp;
}

int lRUCacheGet(LRUCache *cache, int key)
{
	struct buf *q = &cache->htab[key % cache->nq];
	for (struct buf *bp = q->hash_next; bp != q; bp = bp->hash_next)
		if (bp->key == key) {
			buf_update(cache, bp);
			return bp->val;
		}
	return -1;
}

void lRUCachePut(LRUCache *cache, int key, int val)
{
	struct buf *q = &cache->htab[key % cache->nq];
	for (struct buf *bp = q->hash_next; bp != q; bp = bp->hash_next)
		if (bp->key == key) {
			bp->val = val;
			buf_update(cache, bp);
			return;
		}
	/* not in cache -- insert at head of the queue (for example) */
	if (cache->nbuf < cache->nmax) {
		struct buf *bp = buf_insert(cache, key, val);
		buf_update(cache, bp);
		return;
	}
	/* not in cache and cache is filled -- reuse someone's buffer */
	struct buf *bp = cache->lru_head.lru_next;
	bp->key = key;
	bp->val = val;
	/* move to appropriate hash queue */
	bp->hash_prev->hash_next = bp->hash_next;
	bp->hash_next->hash_prev = bp->hash_prev;
	bp->hash_prev = q;
	bp->hash_next = q->hash_next;
	q->hash_next->hash_prev = bp;
	q->hash_next = bp;
	buf_update(cache, bp);
}

void lRUCacheFree(LRUCache *cache)
{
	for (int i = 0; i < cache->nq; i++) {
		struct buf *q = &cache->htab[i], *next;
		for (struct buf *bp = q->hash_next; bp != q; bp = next) {
			next = bp->hash_next;
			free(bp);
		}
	}
	free(cache->htab);
	free(cache);
}
