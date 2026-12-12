int minimumLevel(struct TreeNode *root)
{
	struct TreeNode **q = malloc(100000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	int min_lev;
	long long min_sum = LLONG_MAX;
	for (int lev = 1; head < tail; lev++) {
		int n = tail - head;
		long long sum = 0;
		for (int i = 0; i < n; i++) {
			struct TreeNode *node = q[head++];
			sum += node->val;
			if (node->left)
				q[tail++] = node->left;
			if (node->right)
				q[tail++] = node->right;
		}
		if (sum < min_sum) {
			min_sum = sum;
			min_lev = lev;
		}
	}
	free(q);
	return min_lev;
}
