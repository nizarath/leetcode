struct TreeNode *invertTree(struct TreeNode *root)
{       
	if (!root || (!root->left && !root->right))
		return root;
	struct TreeNode *tmp = root->right;
	root->right = invertTree(root->left);
	root->left = invertTree(tmp);
	return root;
}
