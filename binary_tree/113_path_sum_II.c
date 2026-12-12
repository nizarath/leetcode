/* pass struct instead of so many args */

#define NPATH   2500
static void do_path(struct TreeNode *root, int **paths, int *nret_col, int *cur_path,
			int *path, int pathlen, int sum)
{
	if (!root)
		return;
	path[pathlen++] = root->val;
	if (!root->left && !root->right && root->val == sum) {
		int cur = *cur_path;
		paths[cur] = malloc(pathlen * sizeof(int));
		memcpy(paths[cur], path, pathlen * sizeof(int));
		nret_col[cur] = pathlen;
		(*cur_path)++;
		return;
	}
	/* pathlen already ++ */
	do_path(root->left, paths, nret_col, cur_path, path, pathlen, sum - root->val);
	do_path(root->right, paths, nret_col, cur_path, path, pathlen, sum - root->val);
}

int **pathSum(struct TreeNode *root, int target, int *nret, int **nret_cols)
{
	/* max number of paths = max number of leaves */
	int **res = malloc(NPATH * sizeof(int *));
	*nret_cols = malloc(NPATH * sizeof(int));
	int cur_path = 0;
	int *path = malloc(NPATH * 2 * sizeof(int));
	do_path(root, res, *nret_cols, &cur_path, path, 0, target);
	free(path);
	*nret = cur_path;
	return res;
}
