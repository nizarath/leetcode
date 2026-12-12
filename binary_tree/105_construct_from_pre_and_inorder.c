/* ----------------- construct BT from preorder+inorder -------------- */

static int top;
static struct TreeNode *do_buildTree(int *preorder, int *inorder, int n)
{
	if (n == 0)
		return NULL;
	int val = preorder[top++], i;
	for (i = 0; i < n; i++)
		if (inorder[i] == val)
			break;
	struct TreeNode *root = malloc(sizeof(*root));
	root->val = val;
	root->left = do_buildTree(preorder, inorder, i);
	root->right = do_buildTree(preorder, &inorder[i+1], n - i - 1);
	return root;
}

struct TreeNode *buildTree(int *preorder, int n, int *inorder, int _ignored)
{
	top = 0;
	return do_buildTree(preorder, inorder, n);
}
