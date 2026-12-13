int closestValue(struct TreeNode *root, double target)
{
	int closest = root->val;
	for (struct TreeNode *p = root; p; ) {
		int val = p->val;
		double diff = fabs(val - target);
		double diff_close = fabs(closest - target);

		if (diff < diff_close || (diff == diff_close && val < closest))
			closest = val;

		if (val == target)
			return val;
		else if (target < val)
			p = p->left;
		else
			p = p->right;
	}
	return closest;
}
