/* level order II in bottom up */
/* TODO: is it possible to do with other BFS approach -- 
 *       by pushing to queue right, then left, until queue has 
 *       size of tree, and then reading it from tail to head 
 *       (O(N) still)
 */
/* the same as BFS, just reorganizes output array */

int **levelOrderBottom(struct TreeNode *root, int *n_ret, int **n_ret_cols)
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

	/* reverse the rows and column counts */
	for (int i = 0, j = res_top - 1; i < j; i++, j--) {
		int *tmp_row = res[i];
		res[i] = res[j];
		res[j] = tmp_row;

		int tmp_col = (*n_ret_cols)[i];
		(*n_ret_cols)[i] = (*n_ret_cols)[j];
		(*n_ret_cols)[j] = tmp_col;
	}
	return res;
}
