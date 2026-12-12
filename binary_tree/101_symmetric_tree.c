/* inorder traversal + checking array palindrome will not work for
 * trees like this:
 *	  1
 *	 / \
 *	2   2
 *	/   /
 *     2   2
 */
static bool isMirror(struct TreeNode *p, struct TreeNode *q)
{
	if (!p && !q)
		return true;
	if (!p || !q)
		return false;
	return (p->val == q->val) &&
		isMirror(p->left, q->right) &&
		isMirror(p->right, q->left);
}

bool isSymmetric(struct TreeNode *root)
{
	if (!root)
		return true;
	return isMirror(root->left, root->right);
}
