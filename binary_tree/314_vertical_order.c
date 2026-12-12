struct elem {
	int col;
	int row;
	int row_col;
	int val;
};

/* columns must be tracked per node, and row is by BFS loop, 
 * both go into elem above */
struct qnode {
	struct TreeNode *node;
	int col;
};

static int elem_cmp(const void *ap, const void *bp)
{
	struct elem *a = ap;
	struct elem *b = bp;
	if (a->col != b->col)
		return (a->col > b->col) - (a->col < b->col);
	if (a->row != b->row)
		return (a->row > b->row) - (a->row < b->row);
	return (a->row_col > b->row_col) - (a->row_col < b->row_col);
}

int **verticalOrder(struct TreeNode *root, int *nret,
			int **nret_cols)
{
#define NMAX    1000
	if (!root) {
		*nret = 0;
		*nret_cols = NULL;
		return NULL;
	}
	struct elem *elems = malloc(NMAX * sizeof(*elems));
	int top = 0;

	/* BFS getting correct row/col pairs */
	struct qnode *q = malloc(NMAX * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = (struct qnode){ root, 0 };
	for (int row = 0; head < tail; row++) {
		int n = tail - head;
		for (int i = 0; i < n; i++) {
			struct qnode cur = q[head++];
			elems[top++] = (struct elem){ cur.col, row, i, cur.node->val };
			if (cur.node->left)
				q[tail++] = (struct qnode){ cur.node->left, cur.col - 1 };
			if (cur.node->right)
				q[tail++] = (struct qnode){ cur.node->right, cur.col + 1 };
		}
	}
	free(q);

	/* final array preparing */
	qsort(elems, top, sizeof(*elems), elem_cmp);
	int **cols = malloc(top * sizeof(int *));
	*nret_cols = malloc(top * sizeof(int));
	int col = 0;
	for (int i = 0, j; i < top; i = j) {
		for (j = i; j < top && elems[j].col == elems[i].col; j++)
			;
		int cnt = j - i;
		cols[col] = malloc(cnt * sizeof(int));
		(*nret_cols)[col] = cnt;
		for (int k = 0; k < cnt; k++)
			cols[col][k] = elems[i + k].val;
		col++;
	}
	free(elems);
	*nret = col;
	return cols;
#undef NMAX
}
