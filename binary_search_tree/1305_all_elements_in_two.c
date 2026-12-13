static void do_serialize(struct TreeNode *root, int *arr, int *top)
{
	if (!root)
		return;
	if (!root->left && !root->right) {
		arr[(*top)++] = root->val;
		return;
	}
	do_serialize(root->left, arr, top);
	arr[(*top)++] = root->val;
	do_serialize(root->right, arr, top);
}

int *getAllElements(struct TreeNode *root1, struct TreeNode *root2, int *nret)
{
	int *arr1 = malloc(5000 * sizeof(int));
	int *arr2 = malloc(5000 * sizeof(int));
	int top1 = 0, top2 = 0;
	do_serialize(root1, arr1, &top1);
	do_serialize(root2, arr2, &top2);
	int *arr = malloc((top1 + top2) * sizeof(int));
	int top = 0, i, j;
	for (i = 0, j = 0; i < top1 && j < top2; )
		if (arr1[i] < arr2[j])
			arr[top++] = arr1[i++];
		else 
			arr[top++] = arr2[j++];
	for (; i < top1; i++)
		arr[top++] = arr1[i];
	for (; j < top2; j++)
		arr[top++] = arr2[j];
	free(arr1);
	free(arr2);
	*nret = top;
	return arr;
}
