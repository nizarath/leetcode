/* NOTE: max cannot be macro, or expansion + time limit exceed */
int maxDepth(struct TreeNode *root)
{
	if (!root)
		return 0;
	int ldep = maxDepth(root->left), rdep = maxDepth(root->right);
	return 1 + (ldep > rdep ? ldep : rdep);
}
