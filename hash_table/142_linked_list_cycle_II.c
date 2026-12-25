struct ListNode *detectCycle(struct ListNode *head)
{
	struct ListNode *slow, *fast, *new;

	slow = fast = head;
	while (1) {
		if (!(slow && fast && fast->next))
			return NULL;
		slow = slow->next;
		fast = fast->next->next;
		if (slow == fast)
			break;
	}
	/* not loop start in general, some position inside the cycle */

	new = head;
	/* launch another one */
	for (; new != slow; new = new->next, slow = slow->next)
		;
	return new;
}
