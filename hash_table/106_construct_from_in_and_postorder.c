/* ----------------- construct BT from postorder+inorder -------------- */

/* same but moving backwards in postorder and swapping two calls */

static int top;
static struct TreeNode *do_buildTree(int *inorder, int *postorder, int n)
{
	if (n == 0)
		return NULL;
	int val = postorder[top--], i;
	for (i = 0; i < n; i++)
		if (inorder[i] == val)
			break;
	struct TreeNode *root = malloc(sizeof(*root));
	root->val = val;
	root->right = do_buildTree(&inorder[i+1], postorder, n - i - 1);
	root->left = do_buildTree(inorder, postorder, i);
	return root;
}

struct TreeNode *buildTree(int *inorder, int n, int *postorder, int _ignored)
{
	top = n - 1;
	return do_buildTree(inorder, postorder, n);
}
