bool isEvenOddTree(struct TreeNode *root)
{
	struct TreeNode *queue[100000];
	int head = 0, tail = 0;
	queue[tail++] = root;
	for (bool even = true; head < tail; even = !even) {
		int nlevel = tail - head;
		int prev_val = even ? 0 : 1000001;
		for (int i = 0; i < nlevel; i++) {      /* current level */
			/* analyze even-odd */
			struct TreeNode *node = queue[head++];
			if (even && (node->val <= prev_val || node->val % 2 == 0))
				return false;
			if (!even && (node->val >= prev_val || node->val % 2))
				return false;
			prev_val = node->val;

			/* prepare the next level */
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
	}
	return true;
}
