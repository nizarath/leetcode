struct ListNode *middleNode(struct ListNode *head)
{
	struct ListNode *p;
	int n = 0;
	for (p = head; p; p = p->next)
		n++;
	p = head;
	for (n /= 2; n > 0; n--)
		p = p->next;
	return p;
}
