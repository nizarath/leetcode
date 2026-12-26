/* since the tree is complete, either left or right subtree of each node
 * is perfect tree */
int countNodes(struct TreeNode *root)
{
	if (!root)
		return 0;
	int lh = 0, rh = 0;
	for (struct TreeNode *node = root; node; node = node->left)
		lh++;
	for (struct TreeNode *node = root; node; node = node->right)
		rh++;
	if (lh == rh)
		return (1 << lh) - 1;
	return 1 + countNodes(root->left) + countNodes(root->right);
}
