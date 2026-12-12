/* similar design as in LRU cache task, but 
 * maintaining dynamically-expanding array of frequencies 
 * and array of pointers to last nodes of given frequency (in the common list),
 * to ensure O(1) operations everywhere
 */
struct buf {
	int key;
	int val;
	int freq;
	struct buf *lfu_prev, *lfu_next;
	struct buf *hash_prev, *hash_next;
};

#define MAX_PERQUE      3
#define INIT_MAX_FREQ   16

typedef struct {
	/* hash table with buffers */
	struct buf *htab;
	int nq;	 /* number of hash queues */
	int nmax;       /* capacity */
	int nbuf;       /* <= nmax */
	/* LFU list */
	struct buf lfu_head;
	struct buf **ftail;     /* ftail[f] = tail node of frequency f */
	int fcap;	       /* allocated size of ftail */
} LFUCache;

static void ensure_ftail(LFUCache *cache, int freq)
{
	if (freq < cache->fcap)
		return;
	int new_cap = cache->fcap;
	while (new_cap <= freq)
		new_cap *= 2;
	cache->ftail = realloc(cache->ftail, new_cap * sizeof(struct buf *));
	for (int i = cache->fcap; i < new_cap; i++)
		cache->ftail[i] = NULL;
	cache->fcap = new_cap;
}

/* remove bp from its current pos in LFU list and fix ftail[bp->freq] */
static void lfu_unlink(LFUCache *cache, struct buf *bp)
{
	int f = bp->freq;
	if (cache->ftail[f] == bp) {
		if (bp->lfu_prev != &cache->lfu_head && bp->lfu_prev->freq == f)
			cache->ftail[f] = bp->lfu_prev;
		else
			cache->ftail[f] = NULL;
	}
	bp->lfu_prev->lfu_next = bp->lfu_next;
	bp->lfu_next->lfu_prev = bp->lfu_prev;
}

/* insert bp at tail of freq f (or after prev_tail if f has no nodes yet) */
static void lfu_insert_tail(LFUCache *cache, struct buf *bp, int f, struct buf *prev_tail)
{
	ensure_ftail(cache, f);
	bp->freq = f;
	struct buf *pos = cache->ftail[f] ? cache->ftail[f] : prev_tail;
	bp->lfu_prev = pos;
	bp->lfu_next = pos->lfu_next;
	pos->lfu_next->lfu_prev = bp;
	pos->lfu_next = bp;
	cache->ftail[f] = bp;
}

LFUCache *lFUCacheCreate(int capacity)
{
	LFUCache *cache = malloc(sizeof(*cache));
	cache->nmax = capacity;
	cache->nbuf = 0;
	cache->nq = (capacity + MAX_PERQUE - 1) / MAX_PERQUE;
	cache->htab = calloc(cache->nq, sizeof(struct buf));
	for (int i = 0; i < cache->nq; i++) {
		struct buf *q = &cache->htab[i];
		q->hash_prev = q;
		q->hash_next = q;
	}
	struct buf *lfu = &cache->lfu_head;
	lfu->lfu_next = lfu;
	lfu->lfu_prev = lfu;
	lfu->freq = 0;

	cache->fcap = INIT_MAX_FREQ;
	cache->ftail = calloc(cache->fcap, sizeof(struct buf *));
	return cache;
}

static void buf_insert(LFUCache *cache, int key, int val)
{
	/* buf itself */
	struct buf *bp = malloc(sizeof(*bp));
	bp->key = key;
	bp->val = val;
	/* insert to head of queue (for example) */
	struct buf *q = &cache->htab[key % cache->nq];
	bp->hash_prev = q;
	bp->hash_next = q->hash_next;
	q->hash_next->hash_prev = bp;
	q->hash_next = bp;
	/* insert at tail of freq = 1 (or right after lfu_head if none exist) */
	lfu_insert_tail(cache, bp, 1, &cache->lfu_head);
	/* global stats */
	cache->nbuf++;
}

static void buf_update(LFUCache *cache, struct buf *bp)
{
	int old_f = bp->freq;
	/* anchor for old_f before unlinking; if bp is the only node of old_f,
	 * its predecessor in the list is the tail of prev. freq. group
	 */
	struct buf *fallback = (cache->ftail[old_f] == bp) ? bp->lfu_prev : cache->ftail[old_f];
	lfu_unlink(cache, bp);
	lfu_insert_tail(cache, bp, old_f + 1, fallback);
}

int lFUCacheGet(LFUCache *cache, int key)
{
	struct buf *q = &cache->htab[key % cache->nq];
	for (struct buf *bp = q->hash_next; bp != q; bp = bp->hash_next)
		if (bp->key == key) {
			buf_update(cache, bp);
			return bp->val;
		}
	return -1;
}

void lFUCachePut(LFUCache *cache, int key, int val)
{
	struct buf *q = &cache->htab[key % cache->nq];
	for (struct buf *bp = q->hash_next; bp != q; bp = bp->hash_next)
		if (bp->key == key) {
			bp->val = val;
			buf_update(cache, bp);
			return;
		}
	/* not in cache -- insert */
	if (cache->nbuf < cache->nmax) {
		buf_insert(cache, key, val);
		return;
	}
	/* not in cache and cache is filled -- reuse someone's buffer */
	struct buf *bp = cache->lfu_head.lfu_next;
	lfu_unlink(cache, bp);
	
	/* move to appropriate hash queue */
	bp->hash_prev->hash_next = bp->hash_next;
	bp->hash_next->hash_prev = bp->hash_prev;
	bp->hash_prev = q;
	bp->hash_next = q->hash_next;
	q->hash_next->hash_prev = bp;
	q->hash_next = bp;

	/* reset buf */
	bp->key = key;
	bp->val = val;
	lfu_insert_tail(cache, bp, 1, &cache->lfu_head);
}

void lFUCacheFree(LFUCache *cache)
{
	for (int i = 0; i < cache->nq; i++) {
		struct buf *q = &cache->htab[i], *next;
		for (struct buf *bp = q->hash_next; bp != q; bp = next) {
			next = bp->hash_next;
			free(bp);
		}
	}
	free(cache->htab);
	free(cache->ftail);
	free(cache);
}
