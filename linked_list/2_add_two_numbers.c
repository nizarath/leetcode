 /* TODO: improve to one loop */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2)
{
	struct ListNode *lsum = NULL, **p = &lsum, *tail = NULL;
	int carry = 0;
	for (; l1 && l2; l1 = l1->next, l2 = l2->next) {
		*p = malloc(sizeof(**p));
		int sum = l1->val + l2->val + carry;
		(*p)->val = sum % 10;
		carry = sum / 10;
		p = &(*p)->next;
	}
	if (l1)
		tail = l1;
	else if (l2)
		tail = l2;
	for(; tail; tail = tail->next) {
		*p = malloc(sizeof(**p));
		int sum = tail->val + carry;
		(*p)->val = sum % 10;
		carry = sum / 10;
		p = &(*p)->next;
	}
	if (carry) {
		*p = malloc(sizeof(**p));
		(*p)->val = 1;
		p = &(*p)->next;
	}
	*p = NULL;
	return lsum;
}
