static struct TreeNode *do_upside(struct TreeNode *root, struct TreeNode *new_left,
						struct TreeNode *new_right)
{       
	if (!root)
		return new_right;
	struct TreeNode *left = root->left, *right = root->right;
	root->left = new_left;
	root->right = new_right;
	return do_upside(left, right, root);
}

struct TreeNode *upsideDownBinaryTree(struct TreeNode *root)
{
	return do_upside(root, NULL, NULL);
}
