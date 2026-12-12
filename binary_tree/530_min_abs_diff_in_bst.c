/* TODO: without array alloc? just check neighbouring */
static int do_serialize(struct TreeNode *root, int *arr, int top)
{       
	if (!root)
		return top;
	top = do_serialize(root->left, arr, top);
	arr[top++] = root->val;
	top = do_serialize(root->right, arr, top);
	return top;
}

int getMinimumDifference(struct TreeNode *root)
{
	int *arr = malloc(10000 * sizeof(int));
	int top = do_serialize(root, arr, 0);
	int min = INT_MAX;
	for (int i = 0; i < top-1; i++) {
		int diff = arr[i+1] - arr[i];
		if (diff < min)
			min = diff;
	}
	free(arr);
	return min;
}
