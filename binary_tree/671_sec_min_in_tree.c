/* second minimum value in binary tree */
static void parse_tree(struct TreeNode *root, int root_val, long *second_min)
{
	if (!root || root->val >= *second_min)
		return;
	if (root->val > root_val) {
		*second_min = root->val;
		return; /* children are >= */
	}
	parse_tree(root->left, root_val, second_min);
	parse_tree(root->right, root_val, second_min);
}

int findSecondMinimumValue(struct TreeNode *root)
{
	long second_min = LONG_MAX;
	parse_tree(root, root->val, &second_min);
	return second_min == LONG_MAX ? -1 : second_min;
}
