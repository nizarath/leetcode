int **levelOrder(struct TreeNode *root, int *n_ret, int **n_ret_cols)
{
	if (root == NULL) {
		*n_ret = 0;
		*n_ret_cols = NULL;
		return NULL;
	}
	struct TreeNode *queue[2000];
	int head = 0, tail = 0;
	/* skewed worst case, each level = 1 node */
	int **res = malloc(2000 * sizeof(int *));
	*n_ret_cols = malloc(2000 * sizeof(int));
	int res_top = 0;
	queue[tail++] = root;
	while (tail > head) {
		int nlevel = tail - head; 
		res[res_top] = malloc(nlevel * sizeof(int));
		(*n_ret_cols)[res_top] = nlevel;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *node = queue[head++];
			res[res_top][i] = node->val;
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
		res_top++;
	}
	*n_ret = res_top;
	return res;
}
