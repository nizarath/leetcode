struct TreeNode *findNearestRightNode(struct TreeNode *root, struct TreeNode *u)
{
	struct TreeNode **q = malloc(100000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	for (int lev = 1; head < tail; lev++) {
		int n = tail - head;
		for (int i = 0; i < n; i++) {
			struct TreeNode *node = q[head++];
			if (node == u) {
				if (i < n - 1) {
					struct TreeNode *res = q[head++];
					free(q);
					return res;
				} else {
					free(q);
					return NULL;
				}
			}
			if (node->left)
				q[tail++] = node->left;
			if (node->right)
				q[tail++] = node->right;
		}
	}
	free(q);
	return NULL;
}
