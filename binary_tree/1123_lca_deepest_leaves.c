/* reusing LCA solution from task ... */
static struct TreeNode *do_lca(struct TreeNode *root, struct TreeNode *p,
					struct TreeNode *q)
{
	if (!root || root == p || root == q)
		return root;
	struct TreeNode *lres = do_lca(root->left, p, q);
	struct TreeNode *rres = do_lca(root->right, p, q);
	if (lres && rres)
		return root;
	if (lres && !rres)
		return lres;
	if (rres)
		return rres;
	return NULL;
}

struct TreeNode *lcaDeepestLeaves(struct TreeNode *root)
{
	struct TreeNode *lleaf, *rleaf;
	/* BFS part */
	struct TreeNode **q = malloc(1000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	for (int lev = 1; head < tail; lev++) {
		int n = tail - head;
		for (int i = 0; i < n; i++) {
			struct TreeNode *node = q[head++];
			if (node->left)
				q[tail++] = node->left;
			if (node->right)
				q[tail++] = node->right;
		}
		if (head == tail) {     /* the last level */
			/* need ancestor of ALL nodes here */
			lleaf = q[head - n];
			rleaf = q[head - 1];
		}       /* lleaf == rleaf is handled by LCA automatically */
	}
	free(q);
	/* LCA part */
	return do_lca(root, lleaf, rleaf);
}
