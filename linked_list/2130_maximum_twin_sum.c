/* init fast to head->next to find first mid node */
static struct ListNode *find_mid(struct ListNode *head)
{
	if (!head)
		return NULL;
	struct ListNode *slow = head;
	for (struct ListNode *fast = head->next; fast && fast->next; ) {
		slow = slow->next;
		fast = fast->next->next;
	}
	return slow;
}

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

int pairSum(struct ListNode *head)
{
	struct ListNode *mid = find_mid(head);
	mid->next = rev_list(mid->next);
	int max = -1;
	struct ListNode *p1 = head, *p2 = mid->next;
	for (; p2; p1 = p1->next, p2 = p2->next)
		if (p1->val + p2->val > max)
			max = p1->val + p2->val;
	return max;
}
