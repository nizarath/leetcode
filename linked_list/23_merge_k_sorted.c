/*
 * the only non-trivial issue is merging of pairs of same size in parallel,
 * rather then 1->2->3->... 
 */
static struct ListNode *merge_two(struct ListNode *a, struct ListNode *b)
{
	struct ListNode dummy = { 0 }, *tail = &dummy;
	while (a && b) {
		if (a->val <= b->val) {
			tail->next = a;
			a = a->next;
		} else {
			tail->next = b;
			b = b->next;
		}
		tail = tail->next;
	}
	tail->next = a ? a : b;
	return dummy.next;
}

struct ListNode *mergeKLists(struct ListNode **lists, int k)
{
	if (k == 0)
		return NULL;
	while (k > 1) {
		int half = (k + 1) / 2;
		for (int i = 0; i < k / 2; i++)
			lists[i] = merge_two(lists[i], lists[i + half]);
		k = half;
	}
	return lists[0];
}
