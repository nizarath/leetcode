/* ----------------- cousins in binary tree II ------------------ */

/* sibval is put instead of sib to avoid using overwritten values */
static void do_replace(struct TreeNode *root, int lev, int *sums, int sibval)
{
	if (!root)
		return;
	root->val = sums[lev] - sibval - root->val;
	int sib_left = root->right ? root->right->val : 0;
	int sib_right = root->left ? root->left->val : 0;
	do_replace(root->left, lev + 1, sums, sib_left);
	do_replace(root->right, lev + 1, sums, sib_right);
}

struct TreeNode *replaceValueInTree(struct TreeNode *root)
{
	/* part 1 -- find sums of all levels */

	/* even though at one time queue cannot hold > bottom level nodes,
	 * but indexes advance up to the end */
	struct TreeNode *queue[100000];
	int head = 0, tail = 0;
	int *sums = malloc(100000 * sizeof(int));
	int level = 0;
	queue[tail++] = root;
	while (head < tail) {
		int nlevel = tail - head;
		int sum = 0;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *node = queue[head++];
			sum += node->val;
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
		sums[level++] = sum;
	}

	/* part 2 -- replace each node on level X with sums[X] - (sum of its sibling and itself )*/
	do_replace(root, 0, sums, 0);
	free(sums);
	return root;
}
