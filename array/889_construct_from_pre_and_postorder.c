static struct TreeNode *do_construct(int *pre, int *post, int n)
{
	if (n <= 0)
		return NULL;
	struct TreeNode *root = malloc(sizeof(*root));
	root->val = pre[0];
	int i = 0;
	if (n > 1)
		for (i = 1; i < n && post[i - 1] != pre[1]; i++)
			;
	root->left = do_construct(pre + 1, post, i);
	root->right = do_construct(pre + 1 + i, post + i, n - i - 1);
	return root;
}

struct TreeNode *constructFromPrePost(int *pre, int npre, int *post, int npost)
{
	return do_construct(pre, post, npre);
}
