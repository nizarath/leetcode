int getDecimalValue(struct ListNode *head)
{
	int val;
	for (val = 0; head; head = head->next)
		val = val * 2 + head->val;
	return val;
}
