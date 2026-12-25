/* replaces leftmost pair of minimum sum with sum value until
 * array is sorted (in the worst case there will be one remaining element)
 *
 * returns number of replacements
 *
 * ps list is NON empty
 */
static struct ListNode *build_list(int *arr, int n)
{
	struct ListNode *head = NULL, **p = &head;
	for (int i = 0; i < n; i++) {
		*p = calloc(1, sizeof(**p)); /* to set last to NULL */
		(*p)->val = arr[i];
		p = &(*p)->next;
	}
	return head;
}

static void free_list(struct ListNode *head)
{
	struct ListNode *next;
	for (struct ListNode *p = head; p; p = next) {
		next = p->next;
		free(p);
	}
}

/* O(N^2) (given constraints: n <= 50) replacement loop
 * with if-sorted checks
 */
int minimumPairRemoval(int *nums, int numsSize)
{
	struct ListNode *head = build_list(nums, numsSize);
	int nmerge = 0;
	for (int sorted = 0; !sorted; ) {
		sorted = 1;
		/* > max_len * max_val to be > any accumulated pair */
		int min_val = 60000;
		struct ListNode *min_pair = NULL;
		for (struct ListNode **p = &head; (*p)->next; p = &(*p)->next) {
			/* list is unsorted if exists order-breaking pair */
			if ((*p)->val > (*p)->next->val)
				sorted = 0;
			int val = (*p)->val + (*p)->next->val;
			if (val < min_val) {
				min_pair = *p;
				min_val = val;
			}
		}
		if (sorted)
			break;
		/* min_pair is set unless len=1 (happening only if sorted) */
		struct ListNode *next = min_pair->next;
		min_pair->next = next->next;
		min_pair->val = min_val;
		min_pair->val = min_val;
		free(next);
		nmerge++;
	}
	free_list(head);
	return nmerge;
}
