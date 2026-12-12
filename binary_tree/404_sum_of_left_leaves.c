/* called = 0/1 is invokation as left/right child */
static int do_sum(struct TreeNode *root, int called)
{
	if (!root)
		return 0;
	if (!root->left && !root->right && called == 0)
		return root->val;
	return do_sum(root->left, 0) + do_sum(root->right, 1);
}

int sumOfLeftLeaves(struct TreeNode *root)
{       
	return do_sum(root, 1);
}
