/* counts edges and not vertices, so +1 from both sides is correct */
static int do_longest(struct TreeNode *root, int *max_len)
{
	if (!root)
		return 0;
	int llen = do_longest(root->left, max_len);
	int rlen = do_longest(root->right, max_len);
	int l_edge = (root->left && root->left->val == root->val) ? llen + 1 : 0;
	int r_edge = (root->right && root->right->val == root->val) ? rlen + 1 : 0;
	*max_len = MAX(*max_len, l_edge + r_edge);
	return MAX(l_edge, r_edge);
}

int longestUnivaluePath(struct TreeNode *root)
{
	int max_len = 0;
	do_longest(root, &max_len);
	return max_len;
}
