struct ListNode *partition(struct ListNode *head, int x)
{
	struct ListNode l_head = { 0 }, ge_head = { 0 };
	struct ListNode *l = &l_head, *ge = &ge_head;
	for (struct ListNode *p = head; p; p = p->next)
		if (p->val < x) {
			l->next = p;
			l = p;
		} else {
			ge->next = p;
			ge = p;
		}
	ge->next = NULL;
	l->next = ge_head.next;
	return l_head.next;
}
