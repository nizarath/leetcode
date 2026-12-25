struct ListNode *removeZeroSumSublists(struct ListNode *head)
{
	for (struct ListNode **p = &head; *p; ) {
		int sum = 0;
		for (struct ListNode *t = *p; t; t = t->next) {
			sum += t->val;
			if (sum == 0)
				*p = t->next;
		}
		if (*p)
			p = &(*p)->next;
	}
	return head;
}
