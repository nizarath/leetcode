static void do_sum(struct TreeNode *root, int *number, char *buf, int top)
{       
	if (!root) 
		return;
	buf[top++] = root->val + '0';
	if (!root->left && !root->right) {
		buf[top] = 0;
		int value = 0;
		for (int i = 0; buf[i]; i++)
			value = value * 2 + (buf[i] - '0');
		*number += value;
		return;
	}
	do_sum(root->left, number, buf, top);
	do_sum(root->right, number, buf, top);
}

int sumRootToLeaf(struct TreeNode *root)
{
	int number = 0;
	char buf[1001];
	do_sum(root, &number, buf, 0);
	return number;
}
