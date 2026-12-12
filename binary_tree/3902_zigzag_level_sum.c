long long *zigzagLevelSum(struct TreeNode *root, int *nret)
{
	long long *res = calloc(100000, sizeof(*res));
	int lev;
	struct TreeNode **q = malloc(100000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	for (lev = 1; head < tail; lev++) {
		int nlevel = tail - head;
		/* logic -- breaks early when incorrect node found */
		if (lev % 2) {
			for (int i = 0; i < nlevel; i++) {
				struct TreeNode *cur = q[head + i];
				if (!cur->left)
					break;
				res[lev - 1] += cur->val;
			}
		} else {
			for (int i = nlevel - 1; i >= 0; i--) {
				struct TreeNode *cur = q[head + i];
				if (!cur->right)
					break;
				res[lev - 1] += cur->val;
			}
		}
		/* BFS -- in either case we try all next level */
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *cur = q[head++];
			if (cur->left)
				q[tail++] = cur->left;
			if (cur->right)
				q[tail++] = cur->right;
		}
	}
	*nret = lev - 1;
	free(q);
	return res;
}
