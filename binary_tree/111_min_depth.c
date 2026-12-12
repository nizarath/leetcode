/* NOTE: min cannot be macro, or expansion + time limit exceed */
/* simple maxDepth analogue with taking min will not work 
 * for trees like
 *	     1
 *	      \
 *	       2
 *  since 0 always < 2
 */
int minDepth(struct TreeNode *root)
{
	if (!root)
		return 0;
	if (!root->left)
		return 1 + minDepth(root->right);
	if (!root->right)
		return 1 + minDepth(root->left);
	int ldep = minDepth(root->left), rdep = minDepth(root->right);
	return 1 + (ldep > rdep ? rdep : ldep);
}
