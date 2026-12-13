struct ret {
	int cnt;
	int min;
	int max;
	bool is_bst;
};

/* largest BST size is preserved and passed upwards even when
 * subtree is not BST (= is_bst false is passed)
 */
static struct ret do_largest(struct TreeNode *root)
{
	if (!root)
		return (struct ret) { 0, INT_MAX, INT_MIN, true };
	struct ret l = do_largest(root->left);
	struct ret r = do_largest(root->right);
	if (l.is_bst && r.is_bst && root->val > l.max && root->val < r.min) {
		struct ret ret = {
			l.cnt + r.cnt + 1,
			MIN(root->val, l.min), /* handles case of no left */
			MAX(root->val, r.max),  /* or no right */
			true
		};
		return ret;
	}
	return (struct ret) {
		MAX(l.cnt, r.cnt),
		MIN(root->val, l.min),
		MAX(root->val, r.max),
		false
	};
}

int largestBSTSubtree(struct TreeNode *root)
{
	return do_largest(root).cnt;
}
