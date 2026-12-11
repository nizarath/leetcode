struct ListNode *mergeNodes(struct ListNode *head)
{       
	struct ListNode *slow = head, *fast = head->next;
	while (1) {
		for (; fast->val != 0; fast = fast->next)
			slow->val += fast->val;
		slow->next = fast;
		if (fast->next) {
			slow = fast;
			fast = fast->next;
		} else {
			slow->next = NULL;
			break;
		}
	}
	return head;
}
