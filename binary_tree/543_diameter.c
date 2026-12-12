/* diameter of tree */
/* NOTE it can pass not through root, but it will maximum of
 * height(left)+height(right) for all nodes seen
 */
static int height(struct TreeNode *root, int *max_diam)
{       
	if (!root)
		return 0;
	int l = height(root->left, max_diam);
	int r = height(root->right, max_diam);
	if (l + r > *max_diam)
		*max_diam = l + r;
	return 1 + (l > r ? l : r);
}       

int diameterOfBinaryTree(struct TreeNode *root)
{       
	int max_diam = 0;
	height(root, &max_diam);
	return max_diam;
}       
