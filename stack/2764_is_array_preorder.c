/* it is not like task 255 since tree is not BST,
 * we cannot just extract first elements into array and apply 255,
 * links to parent are important
 */
bool isPreorder(int **nodes, int n, int *n_col)
{
	if (nodes[0][1] != -1)
		return false;
	int *path = malloc(n * sizeof(int));
	int top = 0;
	path[top++] = nodes[0][0];
	for (int i = 1; i < n; i++) {
		int id = nodes[i][0];
		int par = nodes[i][1];
		for ( ; top > 0 && path[top - 1] != par; top--)
			;
		if (top == 0) {
			free(path);
			return false;
		}
		path[top++] = id;
	}
	free(path);
	return true;
}
