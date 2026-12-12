struct ret {
	int sum_part;
	struct TreeNode *node;
};

static struct ret path_sum(struct TreeNode *root, int limit)
{
	if (!root)
		return (struct ret){ INT_MIN, NULL };
	if (!root->left && !root->right) {
		/* sum is analyzed over the whole path independently, hence
		 * root->val is returned */
		struct ret ret = { root->val, root->val < limit ? NULL : root };
		return ret;
	}
	struct ret lret = path_sum(root->left, limit - root->val);
	struct ret rret = path_sum(root->right, limit - root->val);
	struct ret ret;
	ret.sum_part = root->val + (lret.sum_part > rret.sum_part ? lret.sum_part : rret.sum_part);
	if (ret.sum_part < limit)
		ret.node = NULL;
	else
		ret.node = root;
	root->left = lret.node;
	root->right = rret.node;
	return ret;
}

struct TreeNode *sufficientSubset(struct TreeNode *root, int limit)
{
	return path_sum(root, limit).node;
}
