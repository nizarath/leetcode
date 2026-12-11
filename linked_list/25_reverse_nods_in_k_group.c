/* reverses [from; to), and setting from->to */
static struct ListNode *rev(struct ListNode *from, struct ListNode *to)
{
	struct ListNode *p, *next, *accum = to;
	for (p = from; p != to; p = next) {
		next = p->next;
		p->next = accum;
		accum = p;
	}
	return accum;
}

/*
 * roughly the same as 2074_reverse_nodes_in_even_groups.c
 *
 * the important thing is that task never reversed the head (group 1),
 * so this task needs ** (OR dummy)
 *
 * b,c,d are same as in that task, while a is &a->next compared to that
 * task
 */
struct ListNode *reverseKGroup(struct ListNode *head, int k)
{
	if (!head || k <= 1)
		return head;
	struct ListNode **a = &head, *b = head;
	while (b) {
		struct ListNode *c = b;
		int len = 1;
		while (len < k && c->next) {
			c = c->next;
			len++;
		}
		if (len < k)    /* last group < k nodes */
			break;
		struct ListNode *d = c->next;
		*a = rev(b, d);
		a = &b->next;
		b = d;
	}
	return head;
}

