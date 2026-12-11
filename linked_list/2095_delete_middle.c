/* 2-pointer approach deletes second middle in case of even list
 * (for lower middle: fast = head->next)
 */
struct ListNode *deleteMiddle(struct ListNode *head)
{
	struct ListNode **slow = &head;
	for (struct ListNode *fast = head; fast && fast->next; ) {
		slow = &(*slow)->next;
		fast = fast->next->next;
	}
	*slow = (*slow)->next;
	return head;
}
