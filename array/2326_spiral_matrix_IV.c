int **spiralMatrix(int m, int n, struct ListNode *head, int *nret, int **nret_cols)
{
	/* prepare mem */
	int **mat = malloc(m * sizeof(int *));
	*nret_cols = malloc(m * sizeof(int));
	for (int i = 0; i < m; i++) {
		(*nret_cols)[i] = n;
		mat[i] = malloc(n * sizeof(int));
		memset(mat[i], -1, n * sizeof(int));
	}
	*nret = m;
	/* logic */
	int dx = 1, dy = 0;
	int r = 0, c = 0;
	for (struct ListNode *p = head; p; p = p->next) {
		mat[r][c] = p->val;
		int nr = r + dy; 
		int nc = c + dx; 
		if (nr < 0 || nr >= m || nc < 0 || nc >= n || mat[nr][nc] != -1) {
			int tmp = dx;
			dx = -dy;
			dy = tmp;
		} 
		r += dy;
		c += dx;
	}
	return mat;
}
