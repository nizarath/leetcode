static struct TreeNode *do_clone(struct TreeNode *root)
{
	if (!root)
		return NULL;
	struct TreeNode *copy = malloc(sizeof(*copy));
	copy->val = root->val;
	copy->left = do_clone(root->left);
	copy->right = do_clone(root->right);
	return copy;
}

static void do_incr(struct TreeNode *root, int val)
{
	if (!root)
		return;
	root->val += val;
	do_incr(root->left, val);
	do_incr(root->right, val);
}

struct TreeNode **generateTrees(int n, int *nret)
{
	struct TreeNode **trees[9];
	int tree_cnt[9] = { 0 };
	trees[0] = malloc(sizeof(struct TreeNode *));
	trees[0][0] = NULL;
	tree_cnt[0] = 1;
	trees[1] = malloc(sizeof(struct TreeNode *));
	trees[1][0] = malloc(sizeof(struct TreeNode));
	trees[1][0]->val = 1;
	trees[1][0]->left = NULL;
	trees[1][0]->right = NULL;
	tree_cnt[1] = 1;

	for (int nodes = 2; nodes <= n; nodes++) {
		for (int root = 1; root <= nodes; root++)
			tree_cnt[nodes] += tree_cnt[root - 1] * tree_cnt[nodes - root];
		trees[nodes] = malloc(tree_cnt[nodes] * sizeof(struct TreeNode *));
		int top = 0;
		for (int root = 1; root <= nodes; root++)
			for (int i = 0; i < tree_cnt[root - 1]; i++)
				for (int j = 0; j < tree_cnt[nodes - root]; j++) {
					struct TreeNode *new = malloc(sizeof(*new));
					new->val = root;
					new->left = do_clone(trees[root-1][i]);
					new->right = do_clone(trees[nodes-root][j]);
					do_incr(new->right, root);
					trees[nodes][top++] = new;
				}
	}
	*nret = tree_cnt[n];
	return trees[n];
}
