static void do_lonely(struct TreeNode *root, struct TreeNode *sibl, int *res, int *top)
{
	if (!root)
		return;
	if (!sibl) 
		res[(*top)++] = root->val;
	do_lonely(root->left, root->right, res, top);
	do_lonely(root->right, root->left, res, top);
}

int *getLonelyNodes(struct TreeNode *root, int *nret)
{
	int *res = malloc(1000 * sizeof(int));
	int top = 0;
	do_lonely(root, root, res, &top);
	*nret = top;
	return res;
}
