struct ListNode *deleteDuplicatesUnsorted(struct ListNode *head)
{
	int freqs[100000] = { 0 };
	for (struct ListNode *p = head; p; p = p->next)
		freqs[p->val - 1]++;
	struct ListNode **pp;
	for (pp = &head; *pp; )
		if (freqs[(*pp)->val - 1] > 1)
			*pp = (*pp)->next;
		else
			pp = &(*pp)->next;
	return head;
}
