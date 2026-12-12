/* ------------------ most recently used queue ------------- */
/* TODO: rebuild as suggested in hint */

struct node {
	int val;
	struct node *next;
};

typedef struct {
	struct node *head;
} MRUQueue;

MRUQueue *mRUQueueCreate(int n)
{
	MRUQueue *q = malloc(sizeof(*q));
	q->head = NULL;
	for (int i = n; i >= 1; i--) {
		struct node *new = malloc(sizeof(*new));
		new->val = i;
		new->next = q->head;
		q->head = new;
	}
	return q;
}

int mRUQueueFetch(MRUQueue *q, int k)
{
	struct node **p = &q->head;
	for (int i = 1; i < k; i++)
		p = &(*p)->next;
	struct node *moved = *p;
	*p = moved->next;
	for (; *p; p = &(*p)->next)
		;
	*p = moved;
	moved->next = NULL;
	return moved->val;
}

void mRUQueueFree(MRUQueue *q)
{
	struct node *next;
	for (struct node *p = q->head; p; p = next) {
		next = p->next;
		free(p);
	}
	free(q);
}
