struct TreeNode *insertIntoBST(struct TreeNode *root, int n)
{
	if (root == NULL) {
		root = malloc(sizeof(*root));
		root->val = n;
		root->left = NULL;
		root->right = NULL;
	} else if (n < root->val) {
		root->left = insertIntoBST(root->left, n);
	} else if (n > root->val) {
		root->right = insertIntoBST(root->right, n);
	}
	return root;
}
