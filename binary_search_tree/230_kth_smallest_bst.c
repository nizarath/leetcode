/* TODO: see follow-up */
static void do_inorder(struct TreeNode *node, int *k, int *res)
{
	if (!node)
		return;
	do_inorder(node->left, k, res);
	if (--*k == 0) {
		*res = node->val;
		return;
	}
	do_inorder(node->right, k, res);
}

int kthSmallest(struct TreeNode *root, int k)
{
	int res;
	do_inorder(root, &k, &res);
	return res;
}
