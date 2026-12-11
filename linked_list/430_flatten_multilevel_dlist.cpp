class Solution {
private:
/* receives head and returns tail of this level */
Node *do_flatten(Node *head)
{
	Node *p, *next, *child_tail;
	for (p = head; ; p = next) {
		next = p->next; /* in any case continue from the next */
		if (!p->child) {
			if (!next)
				return p;
			continue;
		}
		child_tail = do_flatten(p->child);
		/* connect this and child head */
		p->next = p->child;
		p->child->prev = p;
		p->child = NULL;
		if (!next)
			return child_tail;
		/* contain child tail and next */
		child_tail->next = next;
		next->prev = child_tail;
	}
	return p;
}

public:
Node *flatten(Node *head)
{
	if (!head)
		return NULL;
	do_flatten(head);
	return head;
}
};
