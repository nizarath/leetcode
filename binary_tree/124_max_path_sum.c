/* same pattern as in univalue path task 687:
 * pass upwards the max of l/r+cur but updated
 * external (passed by pointer) sum accounting
 * both l/r + cur
 *
 * case when max(l,r) > l+r+node->val is considered 
 * automatically because *max_sum is already updated
 */
static int do_max_sum(struct TreeNode *node, int *max_sum)
{
	if (!node)
		return 0;
	int left_call = do_max_sum(node->left, max_sum);
	int lsum = MAX(0, left_call);
	int right_call = do_max_sum(node->right, max_sum);
	int rsum = MAX(0, right_call);
	*max_sum = MAX(*max_sum, lsum + rsum + node->val);
	return node->val + MAX(lsum, rsum);
}

int maxPathSum(struct TreeNode *root)
{
	int max_sum = INT_MIN;
	do_max_sum(root, &max_sum);
	return max_sum;
}
