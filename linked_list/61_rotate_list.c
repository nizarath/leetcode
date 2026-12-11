/* instead of rotating by 1, shift by k % len */
struct ListNode *rotateRight(struct ListNode *head, int k)
{       
	if (!head || k == 0)
		return head;
	struct ListNode *tail;
	int len = 1;
	for (tail = head; tail->next; tail = tail->next)
		len++;
	k %= len;
	if (k == 0)
		return head;
	tail->next = head;
	for (int i = 0; i < len - k; i++)
		tail = tail->next;
	head = tail->next;
	tail->next = NULL;
	return head;
}
