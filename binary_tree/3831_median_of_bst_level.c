/* also can naturally be done with BFS queue and O(N) mem */

int icmp(const void *a, const void *b)
{
	int x = *(int *)a;
	int y = *(int *)b;
	return (x > y) - (x < y);
}

static void do_array(struct TreeNode *root, int cur_lev, int need_lev, int *vals, int *top)
{
	if (!root)
		return;
	if (cur_lev == need_lev) {
		vals[(*top)++] = root->val;
		return;
	}
	do_array(root->left, cur_lev + 1, need_lev, vals, top);
	do_array(root->right, cur_lev + 1, need_lev, vals, top);
}

int levelMedian(struct TreeNode *root, int level)
{
	int *vals = malloc(200000 * sizeof(int));
	int top = 0;
	do_array(root, 0, level, vals, &top);
	if (top == 0) {
		free(vals);
		return -1;
	}
	qsort(vals, top, sizeof(int), icmp);
	int med = vals[top / 2];
	free(vals);
	return med;
}
