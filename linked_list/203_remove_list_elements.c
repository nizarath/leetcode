struct ListNode *removeElements(struct ListNode *head, int val)
{
	for (struct ListNode **p = &head; *p; )
		if ((*p)->val == val) 
			*p = (*p)->next;
		else
			p = &(*p)->next;
	return head;
}
