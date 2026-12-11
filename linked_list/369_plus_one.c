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

/* to avoid special processing for the last node, ** */
struct ListNode *plusOne(struct ListNode *head)
{
	head = rev_list(head);
	int carry = 1;
	struct ListNode **p;
	for (p = &head; *p; p = &(*p)->next) {
		int sum = (*p)->val + carry;
		(*p)->val = sum % 10;
		carry = sum / 10;
	}
	if (carry) {
		*p = malloc(sizeof(struct ListNode));
		(*p)->val = 1;
		(*p)->next = NULL;
	}
	return rev_list(head);
}

