struct sum_freq {
	int sum;
	int freq;
	UT_hash_handle hh;
};

static int sf_cmp(const void *ap, const void *bp)
{
	struct sum_freq *a = (struct sum_freq *)ap;
	struct sum_freq *b = (struct sum_freq *)bp;
	return (a->freq < b->freq) - (a->freq > b->freq);
}

static int do_frequent(struct TreeNode *root, struct sum_freq *sum_freq,
			int *top, struct sum_freq **htab)
{
	if (!root)
		return 0;
	int lsum = do_frequent(root->left, sum_freq, top, htab);
	int rsum = do_frequent(root->right, sum_freq, top, htab);
	int sum = lsum + rsum + root->val;
	struct sum_freq *entry = NULL;
	HASH_FIND_INT(*htab, &sum, entry);
	if (entry) {
		entry->freq++;
		return sum;
	}
	entry = &sum_freq[(*top)++];
	entry->sum = sum;
	entry->freq = 1;
	HASH_ADD_INT(*htab, sum, entry);
	return sum;
}

/* there is n subtrees with each node as root */
int *findFrequentTreeSum(struct TreeNode *root, int *nret)
{
	struct sum_freq sum_freq[10000] = { 0 };
	struct sum_freq *htab = NULL;
	int top = 0;
	do_frequent(root, sum_freq, &top, &htab);
	qsort(sum_freq, top, sizeof(*sum_freq), sf_cmp);
	int res_top = 1, max_freq = sum_freq[0].freq;
	for (int i = 1; i < top && sum_freq[i].freq == max_freq; i++)
		res_top++;
	int *res = malloc(res_top * sizeof(int));
	*nret = res_top;
	for (int i = 0; i < res_top; i++)
		res[i] = sum_freq[i].sum;
	return res;
}
