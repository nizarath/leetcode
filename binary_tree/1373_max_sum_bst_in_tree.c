/* here we go bottom-up hence BST validator like in task ...
 * and we cannot invoke again for each node top-down BST validator
 * as will be TLE
 */
struct stuff {
	bool is_bst;    /* only true if 1) children are BST 
			   2) current val is between left max and 
			   right min (hence leetcode hint names) */
	int sum;
	int min_val;
	int max_val;
};

static struct stuff dfs(struct TreeNode *node, int *max_sum)
{
	if (!node)
		return (struct stuff){ true, 0, INT_MAX, INT_MIN };
	struct stuff left = dfs(node->left, max_sum);
	struct stuff right = dfs(node->right, max_sum);
	if (left.is_bst && right.is_bst && left.max_val < node->val
			&& node->val < right.min_val) {
		int sum = left.sum + right.sum + node->val;
		if (sum > *max_sum)
			*max_sum = sum;
		return (struct stuff){ true, sum, 
			MIN(node->val, left.min_val), 
			MAX(node->val, right.max_val) };
	}
	return (struct stuff){ false, -1, -1, -1 };
}

int maxSumBST(struct TreeNode *root)
{
	int max_sum = 0;
	dfs(root, &max_sum);
	return max_sum;
}
