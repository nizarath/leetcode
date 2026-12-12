struct res {
	int sum;
	int cnt;
};

static struct res do_maxav(struct TreeNode *root, double *maxav)
{
	if (!root)
		return (struct res){ 0, 0 };
	struct res l = do_maxav(root->left, maxav);
	struct res r = do_maxav(root->right, maxav);
	int sum = root->val + l.sum + r.sum;
	int cnt = 1 + l.cnt + r.cnt;
	double av = (double)sum / cnt;
	if (av > *maxav)
		*maxav = av;
	return (struct res){ sum, cnt };
}

double maximumAverageSubtree(struct TreeNode *root)
{
	double maxav = 0;
	do_maxav(root, &maxav);
	return maxav;
}
