/* the returned value is sum */
static int do_find_tilt(struct TreeNode *root, int *tilt_sum)
{
	if (!root)
		return 0;
	int lsum = do_find_tilt(root->left, tilt_sum);
	int rsum = do_find_tilt(root->right, tilt_sum);
	*tilt_sum += abs(lsum - rsum);
	return root->val + lsum + rsum;
}

int findTilt(struct TreeNode *root)
{
	int sum = 0;
	do_find_tilt(root, &sum);
	return sum;
}
