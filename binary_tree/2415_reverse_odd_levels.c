struct TreeNode *reverseOddLevels(struct TreeNode *root)
{
#define NMAX    16384
	struct TreeNode **q = malloc(NMAX * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	for (int lev = 0; head < tail; lev++) {
		int n = tail - head;
		if (lev % 2) 
			for (int l = head, r = head + n - 1; l < r; l++, r--) {
				int tmp = q[l]->val;
				q[l]->val = q[r]->val;
				q[r]->val = tmp;
			}
		for (int i = 0; i < n; i++) {
			struct TreeNode *node = q[head++];
			if (node->left) 
				q[tail++] = node->left;
			if (node->right)
				q[tail++] = node->right;
		}	       
	}
	free(q);
	return root;
#undef NMAX
}
