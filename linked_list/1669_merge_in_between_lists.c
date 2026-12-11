/* --------- merge in between linked lists ------------- */

/* we never remove head/tail according to constraints */
struct ListNode *mergeInBetween(struct ListNode *list1, int a, int b,
				struct ListNode *list2)
{       
	int pos = 1;
	struct ListNode *p, *after, *before;
	for (p = list1; ; p = p->next, pos++) {
		if (pos == a)
			after = p;
		if (pos == b + 1) {
			before = p->next;
			break;
		}
	}
	after->next = list2;
	for (p = list2; p->next; p = p->next)
		;
	p->next = before;
	return list1;
}
