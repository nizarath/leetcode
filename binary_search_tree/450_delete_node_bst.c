struct TreeNode *deleteNode(struct TreeNode *root, int key)
{
	struct TreeNode **p = &root;
	while (*p) {
		int val = (*p)->val;
		if (key < val) 
			p = &(*p)->left;
		else if (key > val) 
			p = &(*p)->right;
		else
			break;
	}
	if (!*p)	/* not found, just return */
		return root;
	struct TreeNode *right = (*p)->right;
	*p = (*p)->left;
	while (*p)
		p = &(*p)->right;
	*p = right;
	return root;
}
