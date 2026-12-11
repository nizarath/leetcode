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

struct ListNode *doubleIt(struct ListNode *head)
{
	head = rev_list(head);
	struct ListNode *p;
	int carry = 0;
	for (p = head; p; p = p->next) {
		int val = p->val * 2 + carry;
		p->val = val % 10;
		carry = val / 10;
	}
	head = rev_list(head);
	if (carry == 1) {
		p = malloc(sizeof(*p));
		p->val = 1;
		p->next = head;
		head = p;
	}
	return head;
}
