/* almost the same as "Unique Binary Search Trees II" but even simpler,
jumping += 2 and discarding even n ensures only full trees */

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

struct TreeNode **allPossibleFBT(int n, int *nret)
{
	if (n % 2 == 0) {
		*nret = 0;
		return NULL;
	}
	struct TreeNode **trees[20];
	int tree_cnt[20] = { 0 };
	trees[0] = malloc(sizeof(struct TreeNode *));
	trees[0][0] = NULL;
	tree_cnt[0] = 0;
	trees[1] = malloc(sizeof(struct TreeNode *));
	trees[1][0] = malloc(sizeof(struct TreeNode));
	trees[1][0]->val = 0;
	trees[1][0]->left = NULL;
	trees[1][0]->right = NULL;
	tree_cnt[1] = 1; 
	for (int nodes = 3; nodes <= n; nodes += 2) {
		for (int root = 2; root <= nodes; root += 2)
			tree_cnt[nodes] += tree_cnt[root - 1] * tree_cnt[nodes - root];
		trees[nodes] = malloc(tree_cnt[nodes] * sizeof(struct TreeNode *));
		int top = 0;
		for (int root = 2; root <= nodes; root += 2)
			for (int i = 0; i < tree_cnt[root - 1]; i++) 
				for (int j = 0; j < tree_cnt[nodes - root]; j++) {
					struct TreeNode *new = malloc(sizeof(*new));
					new->val = 0;
					new->left = do_clone(trees[root-1][i]);
					new->right = do_clone(trees[nodes-root][j]);
					trees[nodes][top++] = new;
				}
	}
	*nret = tree_cnt[n];
	return trees[n];
}
