/* --- any serialization is fine here, not necessarily inorder --- */

static int do_serialize(struct TreeNode *root, int *arr, int top)
{
	if (!root)
		return top;
	top = do_serialize(root->left, arr, top);
	arr[top++] = root->val;
	top = do_serialize(root->right, arr, top);
	return top;
}

bool twoSumBSTs(struct TreeNode *root1, struct TreeNode *root2, int target)
{
	int *arr = malloc(10000 * sizeof(int));
	int *arr2 = arr + 5000;
	int n1 = do_serialize(root1, arr, 0);
	int n2 = do_serialize(root2, arr2, 0);
	bool ans = false;
	for (int i = 0; i < n1 && !ans; i++)
		for (int j = 0; j < n2 && !ans; j++)
			if (arr[i] + arr2[j] == target)
				ans = true;
	free(arr);
	return ans;
}
