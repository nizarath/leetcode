/* after is the next node going after the whole root subtree */
static struct TreeNode *do_flatten(struct TreeNode *root, struct TreeNode *after)
{
	if (!root)
		return after;
	root->right = do_flatten(root->left, do_flatten(root->right, after));
	root->left = NULL;
	return root;
}

void flatten(struct TreeNode *root)
{
	do_flatten(root, NULL);
}
