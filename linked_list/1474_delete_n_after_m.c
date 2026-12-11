struct ListNode *deleteNodes(struct ListNode *head, int m, int n)
{
	struct ListNode *p = head;
	for (int i = 1; p; i++) {
		if (i % m == 0) {
			struct ListNode *before = p;
			for (int j = 0; j < n && p->next; j++) 
				p = p->next;
			before->next = p->next;
		}
		p = p->next;
	}
	return head;
}
