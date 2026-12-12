/* NOTE: max cannot be macro, or expansion + time limit exceed */
int maxDepth(struct TreeNode *root)
{       
	if (!root)
		return 0;
	int ldep = maxDepth(root->left), rdep = maxDepth(root->right);
	return 1 + (ldep > rdep ? ldep : rdep);
}

bool isBalanced(struct TreeNode *root)
{
	if (!root)
		return true;
	int ldep = maxDepth(root->left);
	int rdep = maxDepth(root->right);
	if (abs(ldep - rdep) > 1)
		return false;
	return isBalanced(root->left) && isBalanced(root->right);
}
