int *largestValues(struct TreeNode *root, int *nret)
{
	if (root == NULL) {
		*nret = 0;
		return NULL;
	}
	/* even though at one time queue cannot hold > bottom level nodes,
	 * but indexes advance up to the end */
	struct TreeNode *queue[10000];  
	int head = 0, tail = 0; 
	int *res = malloc(10000 * sizeof(int));
	int res_top = 0;
	queue[tail++] = root;
	while (head < tail) {
		int nlevel = tail - head;
		int max = INT_MIN;
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *node = queue[head++];
			if (node->val > max)
				max = node->val;
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
		res[res_top++] = max;
	}
	*nret = res_top;
	return res;
}
