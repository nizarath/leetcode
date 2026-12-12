int *rightSideView(struct TreeNode *root, int *nret)
{       
	if (!root) {
		*nret = 0;
		return NULL; 
	}
	int *res = malloc(100 * sizeof(int));
	int lev;
	struct TreeNode **q = malloc(100 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	for (lev = 0; head < tail; lev++) {
		int nlevel = tail - head;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *cur = q[head++];
			if (i == nlevel - 1)
				res[lev] = cur->val;
			if (cur->left)
				q[tail++] = cur->left;
			if (cur->right)
				q[tail++] = cur->right;
		}
	}
	*nret = lev;
	free(q);
	return res;
}
