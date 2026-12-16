/* for fastest runtime */
#define MAX_N   10000
static int arr[MAX_N];
static int st[MAX_N];

/* either allocate array of values or store (ind, value) in stack */
int *nextLargerNodes(struct ListNode *head, int *returnSize)
{       
	int n = 0;
	for (struct ListNode *p = head; p; p = p->next)
		arr[n++] = p->val;

	/* calloc ensures "not having next larger" elements remain as 0 */
	int *res = calloc(n, sizeof(int));
	int top = 0;
	for (int i = 0; i < n; i++) {
		while (top > 0 && arr[i] > arr[st[top - 1]])
			res[st[--top]] = arr[i];
		st[top++] = i;
	}

	*returnSize = n;
	return res;
}
