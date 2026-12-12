static bool is_same(struct TreeNode *p, struct TreeNode *q)
{       
	if (!p && !q)
		return true;
	if (!p || !q)
		return false;
	return p->val == q->val && is_same(p->left, q->left)
				&& is_same(p->right, q->right);
}

bool isSubtree(struct TreeNode *root, struct TreeNode *sub)
{
	if (!root)
		return !sub;
	return is_same(root, sub) ||
			isSubtree(root->left, sub) || isSubtree(root->right, sub);
}
