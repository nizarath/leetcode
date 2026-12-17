/* linked list solution, average value is cached
 *
 * TODO: circular queue
 */

struct node {
	int val;
	struct node *prev, *next;
};

static void rm_node(struct node *p)
{
	p->prev->next = p->next;
	p->next->prev = p->prev;
}

typedef struct {
	double val;
	int n;
	int n_max;
	struct node head;	/* dummy */
} MovingAverage;

MovingAverage *movingAverageCreate(int size)
{
	MovingAverage *aver = malloc(sizeof(*aver));
	aver->n_max = size;
	aver->n = 0;
	aver->val = 0;
	aver->head.next = &aver->head;
	aver->head.prev = &aver->head;
	return aver;
}

double movingAverageNext(MovingAverage *aver, int val)
{
	double total = aver->val * aver->n;
	if (aver->n >= aver->n_max) {
		struct node *rm = aver->head.prev;
		rm_node(rm);
		total -= rm->val;
		free(rm);
		aver->n--;
	}
	/* add to list */
	struct node *new = malloc(sizeof(*new));
	new->val = val;
	new->next = aver->head.next;
	new->next->prev = new;
	new->prev = &aver->head;
	aver->head.next = new;
	/* recalc */
	aver->val = (total + val) / ++aver->n;
	return aver->val;
}

void movingAverageFree(MovingAverage *aver)
{
	struct node *next;
	for (struct node *p = aver->head.next; p != &aver->head; p = next) {
		next = p->next;
		free(p);
	}
	free(aver);
}
