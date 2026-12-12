int findBottomLeftValue(struct TreeNode *root)
{
	struct TreeNode **q = malloc(10000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	int left_val;
	for (int lev = 1; head < tail; lev++) {
		int n = tail - head;
		for (int i = 0; i < n; i++) { 
			struct TreeNode *node = q[head++];
			if (i == 0)
				left_val = node->val;
			if (node->left)
				q[tail++] = node->left;
			if (node->right)
				q[tail++] = node->right;
		}
	}
	free(q);
	return left_val;
}
