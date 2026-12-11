/* two-pointer approach */
struct ListNode *swapNodes(struct ListNode *head, int k)
{
	/* in the end first will be kth form start, second kth
	 * from end, and end will move off */
	struct ListNode *first, *second, *end;
	int i = 1;
	for (first = head; i < k; i++)
		first = first->next;
	end = first;
	second = head;
	while (end->next) {
		end = end->next;
		second = second->next;
	}
	int tmp = first->val;
	first->val = second->val;
	second->val = tmp;
	return head;
}
