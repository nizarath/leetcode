static struct TreeNode *do_construct(int *nums, int l, int r)
{
	if (l > r)
		return NULL;
	int max_idx = l;
	for (int i = l + 1; i <= r; i++)
		if (nums[i] > nums[max_idx])
			max_idx = i;
	struct TreeNode *node = malloc(sizeof(*node));
	node->val = nums[max_idx];
	node->left = do_construct(nums, l, max_idx-1);
	node->right = do_construct(nums, max_idx+1, r);
	return node;
}

struct TreeNode *constructMaximumBinaryTree(int *nums, int n)
{
	return do_construct(nums, 0, n-1);
}
