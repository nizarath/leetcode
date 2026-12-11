struct node {
	int val;
	struct node *next, *prev;
};

typedef struct {
	int cnt;
	struct node head;
} MyLinkedList;

/* caller checked ind correctness */
struct node *reach_ind(MyLinkedList *ls, int ind)
{
	struct node *p;
	if (ind <= ls->cnt / 2) {
		p = ls->head.next;
		for (int i = 0; i < ind; i++)
			p = p->next;
	} else {
		p = ls->head.prev;
		for (int i = 0; i < ls->cnt - ind - 1; i++)
			p = p->prev;
	}
	return p;
}

MyLinkedList *myLinkedListCreate(void)
{
	MyLinkedList *ls = malloc(sizeof(*ls));
	ls->head.next = ls->head.prev = &ls->head;
	ls->cnt = 0;
	return ls;
}

int myLinkedListGet(MyLinkedList *ls, int ind)
{
	if (ind < 0 || ind >= ls->cnt)
		return -1;
	return reach_ind(ls, ind)->val;
}

void myLinkedListAddAtHead(MyLinkedList *ls, int val)
{
	struct node *node = malloc(sizeof(*node));
	struct node *head = &ls->head;
	node->val = val;
	node->prev = head;
	node->next = head->next;
	head->next->prev = node;
	head->next = node;
	ls->cnt++;
}

void myLinkedListAddAtTail(MyLinkedList *ls, int val)
{
	struct node *node = malloc(sizeof(*node));
	struct node *head = &ls->head;
	node->val = val;
	node->next = head;
	node->prev = head->prev;
	head->prev->next = node;
	head->prev = node;
	ls->cnt++;
}

void myLinkedListAddAtIndex(MyLinkedList *ls, int ind, int val)
{
	if (ind < 0 || ind > ls->cnt)
		return;
	struct node *node = malloc(sizeof(*node));
	node->val = val;
	struct node *p = ind < ls->cnt ? reach_ind(ls, ind) : &ls->head;
	node->prev = p->prev;
	node->next = p;
	p->prev->next = node;
	p->prev = node;
	ls->cnt++;
}

void myLinkedListDeleteAtIndex(MyLinkedList *ls, int ind)
{
	if (ind < 0 || ind >= ls->cnt)
		return;
	struct node *p = reach_ind(ls, ind);
	p->prev->next = p->next;
	p->next->prev = p->prev;
	free(p);
	ls->cnt--;
}

void myLinkedListFree(MyLinkedList *ls)
{
	struct node *next;
	for (struct node *p = ls->head.next; p != &ls->head; p = next) {
		next = p->next;
		free(p);
	}
	free(ls);
}
