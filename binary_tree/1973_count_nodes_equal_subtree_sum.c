static long long do_count(struct TreeNode *root, int *count)
{
	if (!root)
		return 0;
	long long lsum = do_count(root->left, count);
	long long rsum = do_count(root->right, count);
	if (root->val == lsum + rsum)
		(*count)++;
	return root->val + lsum + rsum;
}

int equalToDescendants(struct TreeNode *root)
{
	int count = 0; 
	do_count(root, &count);
	return count;
}
