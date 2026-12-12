static int do_count(struct TreeNode *root, int *cnt)
{
	if (!root)
		return INT_MIN;
	int lmax = do_count(root->left, cnt);
	int rmax = do_count(root->right, cnt);
	int max = MAX(lmax, rmax);
	if (root->val >= max) {
		(*cnt)++;
		return root->val;
	}
	return max;
}

int countDominantNodes(struct TreeNode *root)
{
	int cnt = 0;
	do_count(root, &cnt);
	return cnt;
}
