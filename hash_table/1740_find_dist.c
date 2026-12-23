/* idx != values because the latter <= 10^9 */

static int convert(struct TreeNode *root, int par_idx,
			int (*adj)[3], int *n, int p, int q, int *p_idx, int *q_idx)
{
	if (!root)
		return -1;
	int idx = (*n)++;
	if (root->val == p)
		*p_idx = idx;
	if (root->val == q)
		*q_idx = idx;
	adj[idx][0] = par_idx;
	adj[idx][1] = convert(root->left, idx, adj, n, p, q, p_idx, q_idx);
	adj[idx][2] = convert(root->right, idx, adj, n, p, q, p_idx, q_idx);
	return idx;
}

/* alternative is using LCA algorithms as in hint */
int findDistance(struct TreeNode *root, int p, int q)
{
	int adj[10000][3];
	int n = 0, p_idx, q_idx;
	convert(root, -1, adj, &n, p, q, &p_idx, &q_idx);
	int que[10000];
	int head = 0, tail = 0;
	que[tail++] = p_idx;
	bool visited[10000] = { 0 };
	visited[p_idx] = true;
	for (int dist = 0; head < tail; dist++) {
		int nlevel = tail - head;
		for (int i = 0; i < nlevel; i++) {
			int v_idx = que[head++];
			if (v_idx == q_idx)
				return dist;
			for (int j = 0; j < 3; j++) {
				int link = adj[v_idx][j];
				if (link != -1 && !visited[link]) {
					visited[link] = true;
					que[tail++] = link;
				}
			}
		}
	}
	/* cannot be here */
	return -1;
}
