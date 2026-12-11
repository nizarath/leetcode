struct Node *insert(struct Node *head, int val)
{
	struct Node *new = malloc(sizeof(*new));
	new->val = val;
	if (!head) {
		new->next = new;
		return new;
	}
	struct Node *p;
	for (p = head; p->next != head; p = p->next) {
		/* basic order */
		if (p->val <= val && val <= p->next->val)
			break;
		/* after the largest before the smallest 
		 * (new max or new min) */
		if (p->val > p->next->val && (val >= p->val || val <= p->next->val))
			break;
	}
	new->next = p->next;
	p->next = new;
	return head;
}
