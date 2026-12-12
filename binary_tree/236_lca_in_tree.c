/* initially I wanted to keep parent arg and somehow account for different pathlenghts
 * for p and q, but this is simpler
 */
struct TreeNode *lowestCommonAncestor(struct TreeNode *root, struct TreeNode *p, struct TreeNode *q)
{	       
	if (!root || root == p || root == q)
		return root;
	struct TreeNode *lres = lowestCommonAncestor(root->left, p, q);
	struct TreeNode *rres = lowestCommonAncestor(root->right, p, q);
	if (lres && rres)
		return root;
	if (lres && !rres)
		return lres;
	if (rres)
		return rres;
	return NULL;
}
