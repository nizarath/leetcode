/*  standing before the pair of nodes to update (since single-list),
    hence condition */
struct ListNode *swapPairs(struct ListNode *head)
{
	struct ListNode **p, *next, **move;
	for (p = &head; *p && (*p)->next; p = move) {
		next = (*p)->next;
		move = &(*p)->next;
		(*p)->next = next->next;
		next->next = *p;
		*p = next;
	}
	return head;
}
