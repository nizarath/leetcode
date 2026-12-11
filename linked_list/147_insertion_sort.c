struct ListNode *insertionSortList(struct ListNode *list)
{
	struct ListNode *next, *new_head = NULL, **b;
	for (struct ListNode *a = list; a; a = next) {
		next = a->next;
		for (b = &new_head; *b && (*b)->val < a->val; b = &((*b)->next))
			;
		a->next = *b;
		*b = a;
	}
	return new_head;
}
