static int icmp(const void *a, const void *b)
{
	int x = *(int *)a;
	int y = *(int *)b;
	return (x > y) - (x < y);
}

static void do_del(struct TreeNode *node, struct TreeNode *par,
			int *to_del, int ndel,
			struct TreeNode **res, int *top)
{
	if (!node)
		return;
	if (bsearch(&node->val, to_del, ndel, sizeof(int), icmp)) {
		if (par) {
			if (par->left == node)
				par->left = NULL;
			else
				par->right = NULL;
		}
		if (node->left && !bsearch(&node->left->val, to_del, ndel,
					sizeof(int), icmp))
			res[(*top)++] = node->left;
		if (node->right && !bsearch(&node->right->val, to_del, ndel,
					sizeof(int), icmp))
			res[(*top)++] = node->right;
	}
	do_del(node->left, node, to_del, ndel, res, top);
	do_del(node->right, node, to_del, ndel, res, top);
}

struct TreeNode **delNodes(struct TreeNode *root, int *to_del, int ndel,
				int *nret)
{
	struct TreeNode **res = malloc(1000 * sizeof(*res));
	int top = 0;
	qsort(to_del, ndel, sizeof(int), icmp);
	if (root && !bsearch(&root->val, to_del, ndel, sizeof(int), icmp))
		res[top++] = root;
	do_del(root, NULL, to_del, ndel, res, &top);
	*nret = top;
	return res;
}
