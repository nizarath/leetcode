struct ListNode *removeNodes(struct ListNode *head)
{
	/* reverse */
	struct ListNode *p, *next, *accum = NULL;
	for (p = head; p; p = next) {
		next = p->next;
		p->next = accum;
		accum = p;
	}
	head = accum;
	int max = 0;
	struct ListNode **pp;
	for (pp = &head; *pp; ) {
		if (max > (*pp)->val)
			*pp = (*pp)->next;
		else {
			max = (*pp)->val;
			pp = &(*pp)->next;
		}
	}
	accum = NULL;
	/* reverse back */
	for (p = head; p; p = next) {
		next = p->next;
		p->next = accum;
		accum = p;
	}
	return accum;
}
