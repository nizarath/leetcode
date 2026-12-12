/* -------------- printing the binary tree ----------------- */

static int get_height(struct TreeNode *root)
{
	if (!root)
		return 0;
	int lh = get_height(root->left);
	int rh = get_height(root->right);
	return 1 + (lh > rh ? lh : rh);
}

static void do_print(struct TreeNode *root, char ***arr, int h, int i, int j)
{
	if (!root)
		return;
	sprintf(arr[i][j], "%d", root->val);
	if (root->left)
		do_print(root->left, arr, h, i + 1, j - (1 << (h - i - 1)));
	if (root->right)
		do_print(root->right, arr, h, i + 1, j + (1 << (h - i - 1)));
}

char ***printTree(struct TreeNode *root, int *nret, int **nret_col)
{
	/* alloc mem */
	int h = get_height(root) - 1;
	int m = h + 1, n = (1 << (h + 1)) - 1;
	char ***arr = malloc(m * sizeof(char **));
	for (int i = 0; i < m; i++) {
		arr[i] = malloc(n * sizeof(char *));
		for (int j = 0; j < n; j++) {
			arr[i][j] = malloc(4); /* -99\0 */
			arr[i][j][0] = 0;
		}
	}
	*nret = m;
	*nret_col = malloc(m * sizeof(int));
	for (int i = 0; i < m; i++)
		(*nret_col)[i] = n;

	/* fill everything */
	do_print(root, arr, h, 0, (n-1)/2);
	return arr;
}
