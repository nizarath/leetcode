static struct TreeNode *get_node(struct TreeNode *root, struct TreeNode *par,
		int val, int lev, int *out_lev)
{
	if (!root)
		return NULL;
	if (root->val == val) {
		*out_lev = lev;
		return par;
	}
	struct TreeNode *left = get_node(root->left, root, val, lev + 1, out_lev);
	if (left)
		return left;
	return get_node(root->right, root, val, lev + 1, out_lev);
}

bool isCousins(struct TreeNode *root, int x, int y)
{
	int lev_x = -1, lev_y = -1;
	struct TreeNode *par_x, *par_y;
	par_x = get_node(root, NULL, x, 0, &lev_x);
	par_y = get_node(root, NULL, y, 0, &lev_y);
	return par_x != par_y && lev_x == lev_y;
}
