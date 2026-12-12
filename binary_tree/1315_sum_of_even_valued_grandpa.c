static void do_sum(struct TreeNode *node, struct TreeNode *par,
			struct TreeNode *gpar, int *sum)
{
	if (!node)
		return;
	if (gpar && gpar->val % 2 == 0)
		*sum += node->val;
	do_sum(node->left, node, par ? par : NULL, sum);
	do_sum(node->right, node, par ? par : NULL, sum);
}

int sumEvenGrandparent(struct TreeNode *root)
{
	int sum = 0;
	do_sum(root, NULL, NULL, &sum);
	return sum;
}
