struct ListNode *oddEvenList(struct ListNode *head)
{
	struct ListNode *odd_head = NULL, **odd = &odd_head,
			*even_head = NULL, **even = &even_head, *next;
	for (struct ListNode *p = head; p; p = next) {
		/* process odd */
		*odd = p;
		odd = &(*odd)->next;

		/* odd length */
		p = p->next;
		if (!p)
			break;

		/* process even */
		*even = p;
		even = &(*even)->next;

		next = p->next;
		if (next)
			p->next = next->next;
	}
	*even = NULL;
	*odd = even_head;
	return odd_head;
}
