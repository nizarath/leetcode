/* to reduce size of hashq heads array pointers can be separated like 
 * in Linux kernel
 */
struct buf {
	char *s;
	int cnt;
	struct buf *c_prev, *c_next;    /* cnt links */
	struct buf *h_prev, *h_next;    /* hash table links */
};

/* constraints: 50000 at most, keeping ~3 in queue gives this closest prime */
#define ARR_SIZE	16661
#define INIT_C_CAP      20	      /* initial c_tails capacity */

typedef struct {
	/* hash table with buffers */
	struct buf *htab;
	int nq;	 /* number of hash queues */
	/* count list */
	struct buf c_head;
	struct buf **c_tails;   /* c_tails[cnt] = tail for sublist of count cnt */
	struct buf **c_heads;   /* symmetric counterpart; for allOneDec O(1) */
	int c_cap;	      /* allocated size of c_tails */
} AllOne;

AllOne *allOneCreate(void)
{
	AllOne *ds = malloc(sizeof(*ds));
	ds->nq = ARR_SIZE;
	ds->htab = calloc(ds->nq, sizeof(struct buf));
	for (int i = 0; i < ds->nq; i++) {
		struct buf *q = &ds->htab[i];
		q->h_prev = q;
		q->h_next = q;
	}
	/* list sorted by count */
	struct buf *c_head = &ds->c_head;       /* dummy head */
	c_head->c_next = c_head;
	c_head->c_prev = c_head;
	/* array of pointers to tails of count sublists */
	ds->c_cap = INIT_C_CAP;
	ds->c_tails = calloc(ds->c_cap, sizeof(struct buf *));
	ds->c_heads = calloc(ds->c_cap, sizeof(struct buf *));
	return ds;
}

void allOneFree(AllOne *ds)
{
	for (int i = 0; i < ds->nq; i++) {
		struct buf *q = &ds->htab[i], *next;
		for (struct buf *bp = q->h_next; bp != q; bp = next) {
			next = bp->h_next;
			free(bp->s);
			free(bp);
		}
	}
	free(ds->htab);
	free(ds->c_tails);
	free(ds->c_heads);
	free(ds);
}

static unsigned hash(char *s)
{
	unsigned h;

	for (h = 0; *s; s++)
		h = *s + h * 31;
	return h;
}

/* remove bp from its current pos in count list and fix c_tails[bp->cnt] */
static void c_unlink(AllOne *ds, struct buf *bp)
{
	int cnt = bp->cnt;
	if (ds->c_heads[cnt] == bp)
		ds->c_heads[cnt] = (bp->c_next != &ds->c_head && bp->c_next->cnt == cnt)
				? bp->c_next : NULL;
	if (ds->c_tails[cnt] == bp)
		ds->c_tails[cnt] = (bp->c_prev != &ds->c_head && bp->c_prev->cnt == cnt)
				? bp->c_prev : NULL;
	bp->c_prev->c_next = bp->c_next;
	bp->c_next->c_prev = bp->c_prev;
}

static void ensure_c_tails(AllOne *ds, int cnt)
{
	if (cnt < ds->c_cap)
		return;
	int new_cap = ds->c_cap;
	while (new_cap <= cnt) 
		new_cap *= 2;
	ds->c_tails = realloc(ds->c_tails, new_cap * sizeof(struct buf *));
	ds->c_heads = realloc(ds->c_heads, new_cap * sizeof(struct buf *));
	for (int i = ds->c_cap; i < new_cap; i++) {
		ds->c_heads[i] = NULL;
		ds->c_tails[i] = NULL;
	}
	ds->c_cap = new_cap;
}

/* insert bp at tail of cnt (or after prev_tail if cnt has no nodes yet) */
static void c_link(AllOne *ds, struct buf *bp, int cnt, struct buf *prev_tail)
{
	ensure_c_tails(ds, cnt);	/* correct capacity */
	bp->cnt = cnt;
	/* position after which we insert */
	struct buf *pos = ds->c_tails[cnt] ? ds->c_tails[cnt] : prev_tail;
	if (!ds->c_heads[cnt])
		ds->c_heads[cnt] = bp;
	bp->c_prev = pos;
	bp->c_next = pos->c_next;
	pos->c_next->c_prev = bp;
	pos->c_next = bp;
	ds->c_tails[cnt] = bp;
}

/* when not first time */
static void buf_update(AllOne *ds, struct buf *bp)
{
	int old_cnt = bp->cnt;
	/* anchor for old_cnt before unlinking; if bp is the only node of old_cnt,
	 * its predecessor in the list is the tail of prev. freq. group
	 */
	struct buf *fallback = (ds->c_tails[old_cnt] == bp) ? bp->c_prev : ds->c_tails[old_cnt];
	c_unlink(ds, bp);
	c_link(ds, bp, old_cnt + 1, fallback);
}

/* when first time */
static void buf_insert(AllOne *ds, char *key)
{
	/* buf itself */
	struct buf *bp = malloc(sizeof(*bp));
	bp->s = strdup(key);
	/* insert to head of queue (for example) */
	struct buf *q = &ds->htab[hash(key) % ds->nq];
	bp->h_prev = q;
	bp->h_next = q->h_next;
	q->h_next->h_prev = bp;
	q->h_next = bp;
	/* insert at tail of cnt = 1 (or right after c_head if none exist) */
	c_link(ds, bp, 1, &ds->c_head);
}

void allOneInc(AllOne *ds, char *key)
{
	struct buf *q = &ds->htab[hash(key) % ds->nq];
	for (struct buf *bp = q->h_next; bp != q; bp = bp->h_next)
		if (!strcmp(bp->s, key)) {
			buf_update(ds, bp);
			return;
		}
	buf_insert(ds, key);
}

static void buf_decrease(AllOne *ds, struct buf *bp)
{
	int old_cnt = bp->cnt;
	if (old_cnt == 1) {
		c_unlink(ds, bp);
		bp->h_prev->h_next = bp->h_next;
		bp->h_next->h_prev = bp->h_prev;
		free(bp->s);
		free(bp);
		return;
	}
	struct buf *fallback = (ds->c_heads[old_cnt] == bp)
				? bp->c_prev
				: ds->c_heads[old_cnt]->c_prev;
	c_unlink(ds, bp);
	c_link(ds, bp, old_cnt - 1, fallback);
}

void allOneDec(AllOne *ds, char *key)
{
	struct buf *q = &ds->htab[hash(key) % ds->nq];
	for (struct buf *bp = q->h_next; bp != q; bp = bp->h_next)
		if (!strcmp(bp->s, key)) {
			buf_decrease(ds, bp);
			return;
		}
}

char *allOneGetMaxKey(AllOne *ds)
{
	return ds->c_head.c_prev == &ds->c_head ? "" : ds->c_head.c_prev->s;
}

char *allOneGetMinKey(AllOne *ds)
{
	return ds->c_head.c_next == &ds->c_head ? "" : ds->c_head.c_next->s;
}
