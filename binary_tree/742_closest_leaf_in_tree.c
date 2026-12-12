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

int findClosestLeaf(struct TreeNode *root, int start)
{
	int adj[1001][3];
	int n = 0;
	convert(root, NULL, adj, &n);
	int q[1000];
	int head = 0, tail = 0;
	q[tail++] = start;
	bool visited[1001] = { 0 };
	visited[start] = true;
	while (head < tail) {
		int nlevel = tail - head;
		for (int i = 0; i < nlevel; i++) {
			int v = q[head++];
			for (int j = 0; j < 3; j++) {
				int link = adj[v][j];
				if (link != -1 && !visited[link]) {
					visited[link] = true;
					q[tail++] = link;
				}
			}
			if (adj[v][1] == -1 && adj[v][2] == -1)
				return v;
		}
	}
	/* cannot be here */
	return -1;
}
