struct ListNode *reverseBetween(struct ListNode *head, int l, int r)
{
	int i;
	struct ListNode **p = &head, **before_rev, *accum, *cur;
	for (i = 0; i < l-1; i++)
		p = &(*p)->next;
	before_rev = p;
	accum = *p;
	p = &accum->next;
	for (; i < r-1; i++) {  /* p is fixed and points to next field of first node */
		cur = *p;
		*p = cur->next;
		cur->next = accum;
		accum = cur;
	}
	*before_rev = accum;
	return head;
}
