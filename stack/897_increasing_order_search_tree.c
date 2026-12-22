/* find min(left)->max(left)->root->min(right)->max(right)
 * and return edges (min-l and max-r) upwards
 */
struct ret {
	struct TreeNode *min_left;
	struct TreeNode *max_right;
};

static struct ret do_increasing(struct TreeNode *root)
{
	/* leaf node */
	struct TreeNode *min_left = root;
	struct TreeNode *max_right = root;
	if (root->left) {
		struct ret lret = do_increasing(root->left);
		lret.max_right->right = root;
		min_left = lret.min_left;
	}
	root->left = NULL;
	if (root->right) {
		struct ret rret = do_increasing(root->right);
		root->right = rret.min_left;
		max_right = rret.max_right;
	}
	return (struct ret){ min_left, max_right };
}

struct TreeNode *increasingBST(struct TreeNode *root)
{
	return do_increasing(root).min_left;
}
