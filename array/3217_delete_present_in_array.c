static int icmp(const void *ap, const void *bp)
{
	int a = *(int *)ap;
	int b = *(int *)bp;
	return (a > b) - (a < b);
}

static int _bsearch(int *nums, int n, int val)
{
	for (int l = 0, r = n - 1; l <= r; ) {
		int m = l + (r - l) / 2;
		if (nums[m] == val)
			return m;
		if (nums[m] > val)
			r = m - 1;
		else
			l = m + 1;
	}
	return -1;
}

struct ListNode *modifiedList(int *nums, int n, struct ListNode *head)
{
	qsort(nums, n, sizeof(int), icmp);
	for (struct ListNode **p = &head; *p; )
		if (_bsearch(nums, n, (*p)->val) >= 0)
			*p = (*p)->next;
		else
			p = &(*p)->next;
	return head;
}
