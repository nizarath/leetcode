1. ** approach for single-linked list ("Linus Torvalds style")

- everywhere ugly special cases for head/tail are avoided by using
  ** approach
- for example, this is the insertion at needed position (insertion sort 
example):
	struct ListNode *next, *new_head = NULL, **b;
	for (struct ListNode *a = list; a; a = next) {
		next = a->next;
		for (b = &new_head; *b && (*b)->val < a->val; b = &((*b)->next))
			;
		a->next = *b;
		*b = a;
	}
- and this is the deletion of element: (COND can be (*p)->val == val, etc.)
	for (struct ListNode **p = &head; *p; )
		if (COND((*p)->val)) 
			*p = (*p)->next;
		else
			p = &(*p)->next;
  In deletion case there can be no single loop iteration since either *p only 
changes 
  ("next" field), or p itself, however this code if of course general and much 
better 
  than checking of head separately
- in kernel I use ** approach for less serious data structures where object to 
remove is 
  rarely passed directly (for example in advisory fcntl file locking)
- note that pointers operations & and * are required for such general approach. 
  Languages like Java, C# or Python, even though treat all objects as 
references, 
  still do not allow to take "extra" reference explicitly.

2. double-linked lists
- O(1) removal by passed object address (impossible by **+single), AND again 
zero 
  special cases for head/tail (due to dummy node):
  p->next->prev = p->prev;
  p->prev->next = p->next;
- for almost all serious data structures in kernel I use similar double-linked 
lists 
  (with Linux API names for them for training "muscle memory" and getting used 
to them)
- LFU/LRU caches tasks in leetcode are also done with double-linked lists, 
similarly
  as hash tables

3. 2 pointer approach (slow and fast)
- this is, for example, removal of middle element (task 2095)
struct ListNode *deleteMiddle(struct ListNode *head)
{
	struct ListNode **slow = &head;	
	/* fast = head->next if removing first middle */
	for (struct ListNode *fast = head; fast && fast->next; ) {
		slow = &(*slow)->next;
		fast = fast->next->next;
	}
	*slow = (*slow)->next;
	return head;
}
note ** idea again.
- another examples are finding cycles in read-only single-linked lists
  (tasks 141, 142, and Sedgewick book "Algorithms in C")
- and also swapping the nodes when there is given offset between two moving 
pointers
 (task 1721)

4. one-path reversing of single-list with O(1) memory -- see Sedgewick book 
"Algorithms 
  in C", it is used everywhere
