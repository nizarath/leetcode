bool hasCycle(struct ListNode *head)
{
	struct ListNode *slow, *fast;
	
	slow = fast = head;
	while (1) {
		if (!(slow && fast && fast->next))
			return false;
		slow = slow->next;
		fast = fast->next->next;
		if (slow == fast)
			return true;
	}
}
