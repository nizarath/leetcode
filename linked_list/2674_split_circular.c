static struct ListNode *find_mid(struct ListNode *head)
{
	struct ListNode *slow = head, *fast = head;
	while (fast->next != head && fast->next->next != head) {
		slow = slow->next;
		fast = fast->next->next;
	}
	return slow;
}

struct ListNode **splitCircularLinkedList(struct ListNode *head)
{
	struct ListNode *mid = find_mid(head);
	struct ListNode *head2 = mid->next;
	mid->next = head;
	struct ListNode *p;
	for (p = head2; p->next != head; p = p->next)
		; 
	p->next = head2;
	struct ListNode **res = malloc(2 * sizeof(*res));
	res[0] = head;
	res[1] = head2;
	return res;
}
