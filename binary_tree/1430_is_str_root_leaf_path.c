static bool dfs(struct TreeNode *root, int *arr, int n, int i)
{
	if (!root || i >= n || root->val != arr[i])
		return false;
	if (i == n - 1)
		return !root->left && !root->right;
	return dfs(root->left, arr, n, i + 1) ||
		dfs(root->right, arr, n, i + 1);
}

bool isValidSequence(struct TreeNode *root, int *arr, int n)
{
	return dfs(root, arr, n, 0);
}
