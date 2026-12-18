static bool dfs(int root, int *lchild, int *rchild, bool *visited)
{
	if (root == -1)
		return true;
	if (visited[root])
		return false;
	visited[root] = true;
	return  dfs(lchild[root], lchild, rchild, visited) &&
		dfs(rchild[root], lchild, rchild, visited);
}

bool validateBinaryTreeNodes(int n, int *lchild, int nlchild, int *rchild, int nrchild)
{
	/* checking 1 par in each node */
	int in_deg[n];
	memset(in_deg, 0, sizeof(in_deg));
	for (int i = 0; i < n; i++) {
		int l = lchild[i];
		int r = rchild[i];
		if (l != -1) {
			if (in_deg[l])
				return false;
			in_deg[l] = 1;
		}
		if (r != -1) {
			if (in_deg[r])
				return false;
			in_deg[r] = 1;
		}
	}
	/* check 1 root */
	int root = -1;
	for (int i = 0; i < n; i++) {
		if (in_deg[i])
			continue;
		if (root != -1)
			return false;
		root = i;
	}
	if (root == -1)
		return false;
	/* check all nodes are connected */
	bool visited[n];
	memset(visited, 0, sizeof(visited));
	if (!dfs(root, lchild, rchild, visited))
		return false;
	for (int i = 0; i < n; i++)
		if (!visited[i])
			return false;
	return true;
}
