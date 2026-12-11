/* all special cases are handled in double-pointer design */
struct ListNode *mergeTwoLists(struct ListNode *list1, struct ListNode *list2) 
{
	struct ListNode *next, **b;
	for (struct ListNode *a = list1; a; a = next) {
		next = a->next;
		for (b = &list2; *b && (*b)->val < a->val; b = &((*b)->next))
			;
		a->next = *b;
		*b = a;
	}
	return list2;
}
