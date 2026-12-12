int maxLevelSum(struct TreeNode *root)
{
	/* even though at one time queue cannot hold > bottom level nodes,
	 * but indexes advance up to the end */
	struct TreeNode *queue[10000];
	int head = 0, tail = 0;
	int max_level = 0;
	int max_sum = INT_MIN;
	queue[tail++] = root;
	for (int level = 0; head < tail; level++) {
		int nlevel = tail - head;
		int sum = 0;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *node = queue[head++];
			sum += node->val;
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
		if (sum > max_sum) {
			max_level = level + 1;
			max_sum = sum;
		}
	}
	return max_level;
}
