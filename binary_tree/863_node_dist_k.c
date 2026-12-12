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

static void do_distance(int (*adj)[3], int v, int k, int *res, int *top, bool *visited)
{
	visited[v] = true;
	if (k == 0) {
		res[(*top)++] = v;
		return;
	}
	for (int i = 0; i < 3; i++) {
		int link = adj[v][i];
		if (link != -1 && !visited[link])
			do_distance(adj, link, k-1, res, top, visited);
	}
}

int *distanceK(struct TreeNode *root, struct TreeNode *target, int k, int *nret)
{
	int adj[501][3];
	int n = 0;
	convert(root, NULL, adj, &n);
	bool visited[501] = { 0 };
	int *res = malloc(500 * sizeof(int));
	int top = 0;
	do_distance(adj, target->val, k, res, &top, visited);
	*nret = top;
	return res;
}
