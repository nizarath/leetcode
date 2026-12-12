struct num {
	int cnt;
	int sum;
};

static struct num do_aver(struct TreeNode *node, int *n)
{       
	if (!node)
		return (struct num){ 0, 0 };
	struct num lres = do_aver(node->left, n);
	struct num rres = do_aver(node->right, n);
	int cnt = lres.cnt + rres.cnt + 1;
	int sum = lres.sum + rres.sum + node->val;
	if (sum / cnt == node->val)
		(*n)++;
	return (struct num){ cnt, sum };
}

int averageOfSubtree(struct TreeNode *root)
{
	int n = 0;
	do_aver(root, &n);
	return n;
}
