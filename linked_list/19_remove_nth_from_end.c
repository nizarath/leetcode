struct ListNode *removeNthFromEnd(struct ListNode *head, int n)
{       
	struct ListNode *p1 = head, **p2 = &head;
	for (int i = 0; i < n; i++)
		p1 = p1->next;
	while (p1) {
		p1 = p1->next;
		p2 = &(*p2)->next;
	}
	*p2 = (*p2)->next;
	return head;
}
