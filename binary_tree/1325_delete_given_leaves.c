static struct TreeNode *do_remove(struct TreeNode *root, struct TreeNode *par, int target)
{
	if (!root)
		return NULL;
	if (!root->left && !root->right && root->val == target)
		return NULL;
	root->left = do_remove(root->left, root, target);
	root->right = do_remove(root->right, root, target);
	if (!root->left && !root->right && target == root->val)
		return NULL;
	return root;
}

struct TreeNode *removeLeafNodes(struct TreeNode *root, int target)
{
	return do_remove(root, NULL, target);
}
