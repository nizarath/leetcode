/* pretty trivial, uses linear probing -- see K&R */
/* same as hash set except that key is not a value */

struct buf {
	int key;		/* constraints: 0-10^6 */
	int val;		/*  same */
	struct buf *next, *prev;
};

typedef struct {
	struct buf *tab;
	int nq;
} MyHashMap;

#define NMAX_EL	 10000
#define NMAX_IN_QUEUE   5

MyHashMap *myHashMapCreate(void)
{
	MyHashMap *map = malloc(sizeof(*map));
	map->nq = NMAX_EL / NMAX_IN_QUEUE;
	map->tab = malloc(map->nq * sizeof(struct buf));
	for (int i = 0; i < map->nq; i++) {     /* set dummy head */
		struct buf *q = &map->tab[i];
		q->next = q;
		q->prev = q;
	}
	return map;
}

static struct buf *get_node(MyHashMap *map, int key)
{
	struct buf *q = &map->tab[key % map->nq];
	for (struct buf *bp = q->next; bp != q; bp = bp->next)
		if (bp->key == key)
			return bp;
	return NULL;
}

void myHashMapPut(MyHashMap *map, int key, int val)
{
	struct buf *bp = get_node(map, key);
	if (bp) {
		bp->val = val;
		return;
	}
	struct buf *q = &map->tab[key % map->nq];
	bp = malloc(sizeof(*bp));
	bp->key = key;
	bp->val = val;
	bp->next = q->next;
	bp->prev = q;
	q->next->prev = bp;
	q->next = bp;
}

void myHashMapRemove(MyHashMap *map, int key)
{
	struct buf *bp = get_node(map, key);
	if (bp == NULL)
		return;
	bp->next->prev = bp->prev;
	bp->prev->next = bp->next;
	free(bp);
}

int myHashMapGet(MyHashMap *map, int key)
{
	struct buf *bp = get_node(map, key);
	return bp ? bp->val : -1;
}

void myHashMapFree(MyHashMap *map)
{
	for (int i = 0; i < map->nq; i++) {
		struct buf *q = &map->tab[i], *next;
		for (struct buf *bp = q->next; bp != q; bp = next) {
			next = bp->next;
			free(bp);
		}
	}
	free(map->tab);
	free(map);
}
