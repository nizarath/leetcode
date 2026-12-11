struct ListNode *reverseList(struct ListNode *head)
{
	struct ListNode *cur, *next, *accum = NULL;
	for (cur = head; cur; cur = next) {
		next = cur->next; 
		cur->next = accum;
		accum = cur;
	}
	return accum;
}
