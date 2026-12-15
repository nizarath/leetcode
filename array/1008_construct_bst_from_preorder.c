/* -------------- construct BST from preorder traversal -------------- */
/* note that it is bSt */

static struct TreeNode *bst_insert(struct TreeNode *root, int val)
{
	if (root == NULL) {
		root = malloc(sizeof(*root));
		root->val = val;
		root->left = NULL;
		root->right = NULL;
	} else if (val < root->val) {
		root->left = bst_insert(root->left, val);
	} else if (val > root->val) {
		root->right = bst_insert(root->right, val);
	}
	return root;
}

struct TreeNode *bstFromPreorder(int *preorder, int npreorder)
{
	struct TreeNode *root = NULL;
	for (int i = 0; i < npreorder; i++)
		root = bst_insert(root, preorder[i]);
	return root;
}
