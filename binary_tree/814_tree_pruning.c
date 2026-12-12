static struct TreeNode *do_prune(struct TreeNode *root)
{
	if (!root)
		return NULL;
	if (root->val != 1 && !root->left && !root->right)
		return NULL;
	root->left = do_prune(root->left);
	root->right = do_prune(root->right);
	if (root->val != 1 && (!root->left && !root->right))
		return NULL;
	return root;
}

struct TreeNode *pruneTree(struct TreeNode *root)
{
	return do_prune(root);
}
