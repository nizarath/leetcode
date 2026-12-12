double *averageOfLevels(struct TreeNode *root, int *nret)
{
	double *res = malloc(10000 * sizeof(double));
	int res_top = 0;
	struct TreeNode *q[10000];
	int head = 0, tail = 0;
	q[tail++] = root;
	while (head < tail) {
		int nlevel = tail - head;
		double sum = 0;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *p = q[head++];
			sum += p->val;
			if (p->left)
				q[tail++] = p->left;
			if (p->right)
				q[tail++] = p->right;
		}
		res[res_top++] = sum / nlevel;
	}
	*nret = res_top;
	return res;
}
