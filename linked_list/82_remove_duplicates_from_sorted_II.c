struct ListNode *deleteDuplicates(struct ListNode *head)
{
	for (struct ListNode **p = &head; *p && (*p)->next; )
		if ((*p)->val == (*p)->next->val) {
			int val = (*p)->val;
			while (*p && (*p)->val == val)
				*p = (*p)->next;
		} else
			p = &(*p)->next; 
	return head;
}
