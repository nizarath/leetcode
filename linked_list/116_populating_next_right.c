static void do_connect(struct Node *root, struct Node *next)
{
	if (!root)
		return;
	root->next = next;
	do_connect(root->left, root->right);
	do_connect(root->right, next ? next->left : NULL);
}

struct Node *connect(struct Node *root)
{
	do_connect(root, NULL);
	return root;
}
