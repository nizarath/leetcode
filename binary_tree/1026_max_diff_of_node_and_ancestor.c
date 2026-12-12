struct extrem {
	int min;
	int max;
};

static struct extrem do_max_diff(struct TreeNode *root, int *max_diff)
{
	if (!root)
		return (struct extrem){ INT_MAX, INT_MIN };
	/* against overflow crashes */
	if (!root->left && !root->right)
		return (struct extrem){ root->val, root->val };
	struct extrem lres = do_max_diff(root->left, max_diff);
	struct extrem rres = do_max_diff(root->right, max_diff);
	int min = lres.min < rres.min ? lres.min : rres.min;
	int max = lres.max > rres.max ? lres.max : rres.max;
	if (abs(min - root->val) > *max_diff)
		*max_diff = abs(min - root->val);
	if (abs(max - root->val) > *max_diff)
		*max_diff = abs(max - root->val);
	if (root->val < min)
		min = root->val;
	if (root->val > max)
		max = root->val;
	return (struct extrem){ min, max };
}

int maxAncestorDiff(struct TreeNode *root)
{
	int max_diff = 0;
	do_max_diff(root, &max_diff);
	return max_diff;
}
