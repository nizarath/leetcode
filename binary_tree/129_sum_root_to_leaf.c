static void do_sumNumbers(struct TreeNode *root, int val, int *sum)
{
	if (!root) 
		return;
	if (!root->left && !root->right) {
		*sum += val*10 + root->val;
		return;
	}
	do_sumNumbers(root->left, val*10 + root->val, sum);
	do_sumNumbers(root->right, val*10 + root->val, sum);
}

int sumNumbers(struct TreeNode *root)
{
	int sum = 0;
	do_sumNumbers(root, 0, &sum);
	return sum;
}
