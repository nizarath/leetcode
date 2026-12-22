static struct ListNode *mknode(int val, struct ListNode *next)
{
	struct ListNode *node = malloc(sizeof(*node));
	node->val = val;
	node->next = next;
	return node;
}

/* carry must be updated after recursive call */
static struct ListNode *rec_adder(struct ListNode *l1, struct ListNode *l2,
				int *carry)
{
	if (!l1 && !l2)
		return NULL;
	struct ListNode *res = rec_adder(l1->next, l2->next, carry);
	int sum = l1->val + l2->val + *carry;
	int val = sum % 10;
	*carry = sum / 10;
	return mknode(val, res);
}

struct ListNode *addTwoNumbers(struct ListNode *l1, struct ListNode *l2)
{
	int len1 = 0, len2 = 0;
	struct ListNode *p;
	for (p = l1; p; p = p->next)
		len1++;
	for (p = l2; p; p = p->next)
		len2++;
	while (len1 > len2) {
		l2 = mknode(0, l2);
		len2++;
	}
	while (len2 > len1) {
		l1 = mknode(0, l1);
		len1++;
	}
	int carry = 0;
	p = rec_adder(l1, l2, &carry);
	return carry ? mknode(carry, p) : p;
}
