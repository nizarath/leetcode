struct ListNode *deleteDuplicates(struct ListNode *head)
{
	for (struct ListNode *p = head; p && p->next; )
		if (p->val == p->next->val)
			p->next = p->next->next;
		else
			p = p->next;
	return head;
}
