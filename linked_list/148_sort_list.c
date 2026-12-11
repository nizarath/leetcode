/* cuts given size starting from head and returns remaining */
static struct ListNode *split(struct ListNode *head, int step)
{
	struct ListNode *p = head;
	for (int i = 1; p && p->next && i < step; i++)
		p = p->next;
	if (!p)
		return NULL;
	struct ListNode *tail = p->next;
	p->next = NULL;
	return tail;
}

/* receives and returns double pointer, otherwise pass *** */
static struct ListNode **merge(struct ListNode *l, struct ListNode *r, struct ListNode **tail)
{
	while (l && r) {
		if (l->val <= r->val) {
			*tail = l;
			l = l->next;
		} else {
			*tail = r;
			r = r->next;
		}
		tail = &((*tail)->next);
	}
	/* append remaining */
	for (*tail = l ? l : r; *tail; tail = &((*tail)->next))
		;
	return tail;
}

/* O(NlogN) and O(1) mem solution */
struct ListNode *sortList(struct ListNode *list)
{
	struct ListNode *p, *left, *right, **tail;
	int len = 0;
	for (p = list; p; p = p->next)
		len++;
	for (int step = 1; step < len; step *= 2) {
		tail = &list;
		for (p = list; p; ) {
			left = p;
			right = split(p, step);
			p = split(right, step);
			tail = merge(left, right, tail);
		}
	}
	return list;
}
