static int icmp(const void *ap, const void *bp)
{
	int a = *(int *)ap;
	int b = *(int *)bp;
	return (a > b) - (a < b);
}

/* even though len >= 1, harmonious subseq means dif(max,min)=1,
 * hence lmax is set to 0 */
int findLHS(int *nums, int n)
{
	qsort(nums, n, sizeof(int), icmp);
	int lmax = 0, prev = nums[0], nprev = 0;
	for (int i = 0; i < n; ) {
		int cur = nums[i];
		int ncur = 0;
		for (; i < n && nums[i] == cur; i++)
			ncur++;
		if (cur - prev == 1 && nprev + ncur > lmax)
			lmax = nprev + ncur;
		prev = cur;
		nprev = ncur;
	}
	return lmax;
}
