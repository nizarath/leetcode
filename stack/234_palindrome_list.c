static struct ListNode *rev_list(struct ListNode *head)
{
	struct ListNode *cur, *next, *accum = NULL;
	for (cur = head; cur; cur = next) {
		next = cur->next;
		cur->next = accum;
		accum = cur;
	}
	return accum;
}

/* reverse the second half of the list */
bool isPalindrome(struct ListNode* head)
{
	int n;
	struct ListNode *p, *tail, *p2;
	for (n = 0, p = head; p; n++, p = p->next)
		;
	/* works for both odd and even n */
	p = head;
	for (int i = 0; i < (n + 1) / 2; i++)
		p = p->next;
	tail = rev_list(p);     /* O(n), O(1) */
	bool res = true;
	for (p = head, p2 = tail; p2; p = p->next, p2 = p2->next)
		if (p->val != p2->val) {
			res = false;
			break;
		}
	rev_list(tail);
	return res;
}
