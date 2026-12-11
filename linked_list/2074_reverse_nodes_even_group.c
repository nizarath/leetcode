/* reverses [from; to) */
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

/* naming is as in the hints, a,b,c,d */
/* group is the supposed length flipping reversal,
 * and len is actual length
 */
struct ListNode *reverseEvenLengthGroups(struct ListNode *head)
{
	struct ListNode *a = NULL, *b = head;
	for (int group = 1; b; group++) {
		struct ListNode *c = b;
		int len = 1;
		while (len < group && c->next) {
			c = c->next;
			len++;
		}
		struct ListNode *d = c->next;
		if (len % 2 == 0) {
			a->next = rev(b, d);
			/* b->next already = d */
			a = b;
		} else
			a = c;
		b = d;
	}
	return head;
}

