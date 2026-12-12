/* without passing, just be comparing with immediate children,
 * will wrongly return true in cases like
 *	 6
 *	/ \
 *       3   7
 *	  / \
 *	 1   8
 */
static bool do_isValidBST(struct TreeNode *root, long min, long max)
{       
	if (!root)
		return true; 
	if (root->val <= min || root->val >= max)
		return false;
	return  do_isValidBST(root->left, min, root->val) &&
		do_isValidBST(root->right, root->val, max);
}

bool isValidBST(struct TreeNode *root)
{
	return do_isValidBST(root, LONG_MIN, LONG_MAX);
}
