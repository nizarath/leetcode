struct TreeNode *searchBST(struct TreeNode *root, int val)
{
	for (struct TreeNode *p = root; p; ) {
		if (val == p->val)
			return p;
		if (val < p->val)
			p = p->left;
		else
			p = p->right;
	}
	return NULL;
}
