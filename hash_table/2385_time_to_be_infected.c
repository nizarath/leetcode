/* TODO: even simpler option without graph allocation? */

static void convert(struct TreeNode *root, struct TreeNode *par,
			int (*adj)[3], int *n)
{
	if (!root)
		return;
	(*n)++;
	int v = root->val;
	adj[v][0] = par ? par->val : -1;
	adj[v][1] = root->left ? root->left->val : -1;
	adj[v][2] = root->right ? root->right->val : -1;
	convert(root->left, root, adj, n);
	convert(root->right, root, adj, n);
}

int amountOfTime(struct TreeNode *root, int start)
{
	int (*adj)[3] = malloc(100001 * sizeof(*adj));
	int n = 0;
	convert(root, NULL, adj, &n);
	int *q = malloc(100001 * sizeof(int));
	int head = 0, tail = 0;
	q[tail++] = start;
	bool *infected = calloc(100001, 1);
	int time = 0;
	infected[start] = true;
	for (; head < tail; time++) {
		int nlevel = tail - head;
		for (int i = 0; i < nlevel; i++) {
			int v = q[head++];
			for (int j = 0; j < 3; j++) {
				int link = adj[v][j];
				if (link != -1 && !infected[link]) {
					infected[link] = true;
					q[tail++] = link;
				}
			}
		}
	}
	free(infected);
	free(adj);
	free(q);
	return time - 1;
}
