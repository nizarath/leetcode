/* pretty trivial, uses linear probing -- see K&R */

struct buf {
	int key;		/* constraints: 0-10^6 */
	struct buf *next, *prev;
};

typedef struct {
	struct buf *tab;
	int nq;
} MyHashSet;

#define NMAX_EL	 10000
#define NMAX_IN_QUEUE   5

MyHashSet *myHashSetCreate(void)
{
	MyHashSet *set = malloc(sizeof(*set));
	set->nq = NMAX_EL / NMAX_IN_QUEUE;
	set->tab = malloc(set->nq * sizeof(struct buf));
	for (int i = 0; i < set->nq; i++) {     /* set dummy head */
		struct buf *q = &set->tab[i];
		q->next = q;
		q->prev = q;
	}
	return set;
}

static struct buf *get_node(MyHashSet *set, int key)
{
	struct buf *q = &set->tab[key % set->nq];
	for (struct buf *bp = q->next; bp != q; bp = bp->next)
		if (bp->key == key)
			return bp;
	return NULL;
}

void myHashSetAdd(MyHashSet *set, int key)
{
	if (get_node(set, key))
		return;
	struct buf *q = &set->tab[key % set->nq];
	struct buf *bp = malloc(sizeof(*bp));
	bp->key = key;
	bp->next = q->next;
	bp->prev = q;
	q->next->prev = bp;
	q->next = bp;
}

void myHashSetRemove(MyHashSet *set, int key)
{
	struct buf *bp = get_node(set, key);
	if (bp == NULL)
		return;
	bp->next->prev = bp->prev;
	bp->prev->next = bp->next;
	free(bp);
}

bool myHashSetContains(MyHashSet *set, int key)
{
	return get_node(set, key) != NULL;
}

void myHashSetFree(MyHashSet *set)
{
	for (int i = 0; i < set->nq; i++) {
		struct buf *q = &set->tab[i], *next;
		for (struct buf *bp = q->next; bp != q; bp = next) {
			next = bp->next;
			free(bp);
		}
	}
	free(set->tab);
	free(set);
}
