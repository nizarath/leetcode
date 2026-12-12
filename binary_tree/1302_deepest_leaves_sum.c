static int get_height(struct TreeNode *root)
{
	if (!root)
		return 0;
	int lh = get_height(root->left);
	int rh = get_height(root->right);
	return 1 + (lh > rh ? lh : rh);
}

static void do_deepest_sum(struct TreeNode *root, int h, int lev, int *sum)
{
	if (!root)
		return;
	if (!root->left && !root->right && lev == h) {
		*sum += root->val;
		return;
	}
	do_deepest_sum(root->left, h, lev + 1, sum);
	do_deepest_sum(root->right, h, lev + 1, sum);
}

int deepestLeavesSum(struct TreeNode *root)
{
	int h = get_height(root);
	int sum = 0;
	do_deepest_sum(root, h, 1, &sum);
	return sum;
}
