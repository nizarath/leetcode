static void do_longest(struct TreeNode *node, bool to_left, int cur_len, int *max_len)
{
	if (!node)
		return;
	if (cur_len > *max_len)
		*max_len = cur_len;
	if (to_left) {
		do_longest(node->left, false, cur_len + 1, max_len);
		do_longest(node->right, true, 1, max_len);
	} else {
		do_longest(node->right, true, cur_len + 1, max_len);
		do_longest(node->left, false, 1, max_len);
	}
}

int longestZigZag(struct TreeNode *root)
{
	int max_len = 0;
	do_longest(root, true, 0, &max_len);
	do_longest(root, false, 0, &max_len);
	return max_len;
}
