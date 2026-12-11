struct ListNode *sortLinkedList(struct ListNode *head)
{       
	for (struct ListNode **p = &head; *p; )
		if ((*p)->val < 0 && p != &head) {
			struct ListNode *moved = *p;
			*p = moved->next;
			moved->next = head;
			head = moved;
		} else
			p = &(*p)->next;
	return head;
}
