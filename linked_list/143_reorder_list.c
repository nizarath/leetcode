static struct ListNode *rev_list(struct ListNode *head)
{
	struct ListNode *p, *next, *accum = NULL;
	for (p = head; p; p = next) {
		next = p->next;
		p->next = accum;
		accum = p;
	}
	return accum;
}

/* find middle -> reverse second half -> merge them */
void reorderList(struct ListNode *head)
{
	if (!head || !head->next)
		return;
	/* for even gives second mid (fast=head->next for first) --
	 * choice doesn't matter because the latter code relies only
	 * on first half >= second half */
	struct ListNode *slow = head, *fast = head;
	while (fast && fast->next) {
		slow = slow->next;
		fast = fast->next->next;
	}
	/* slow is mid = tail of first half */
	struct ListNode *head2 = rev_list(slow->next);
	slow->next = NULL;
	struct ListNode *l1 = head, *l2 = head2;
	while (l2) {
		struct ListNode *n1 = l1->next;
		struct ListNode *n2 = l2->next;
		l1->next = l2;
		l2->next = n1;
		l1 = n1;
		l2 = n2;
	}
}
