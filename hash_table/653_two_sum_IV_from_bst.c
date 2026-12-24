static void inorder(struct TreeNode *root, int *arr, int *top)
{
	if (!root)
		return;
	inorder(root->left, arr, top);
	arr[(*top)++] = root->val;
	inorder(root->right, arr, top);
}

bool findTarget(struct TreeNode *root, int k)
{
	int *arr = malloc(10000 * sizeof(int));
	int top = 0;
	inorder(root, arr, &top);
	for (int l = 0, r = top - 1; l < r; ) {
		int sum = arr[l] + arr[r];
		if (sum == k) {
			free(arr);
			return true;
		}
		if (sum < k)
			l++;
		else
			r--;
	}
	free(arr);
	return false;
}
