/* out of bound access is impossible due to constraints */
static bool do_flip(struct TreeNode *root, int *preorder, int *pre_top, int *res, int *res_top)
{
	if (!root)
		return true;
	if (root->val != preorder[*pre_top])
		return false;
	(*pre_top)++;
	if (root->left && root->left->val != preorder[*pre_top]) {
		res[(*res_top)++] = root->val;
		return  do_flip(root->right, preorder, pre_top, res, res_top) &&
			do_flip(root->left, preorder, pre_top, res, res_top);
	}
	return  do_flip(root->left, preorder, pre_top, res, res_top) &&
		do_flip(root->right, preorder, pre_top, res, res_top);
}

int *flipMatchVoyage(struct TreeNode *root, int *preorder, int n, int *nret)
{
	int *res = malloc(n * sizeof(int));
	int res_top = 0, pre_top = 0;
	if (!do_flip(root, preorder, &pre_top, res, &res_top)) {
		res[0] = -1;
		*nret = 1;
		return res;
	}
	*nret = res_top;
	return res;
}
