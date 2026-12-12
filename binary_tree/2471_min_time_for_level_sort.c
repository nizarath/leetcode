/* TODO: see this algorithm in Sedgewick */

struct elem {
	int val;
	int idx;
};

static int elem_cmp(const void *ap, const void *bp)
{
	struct elem *a = ap;
	struct elem *b = bp;
	return (a->val > b->val) - (a->val < b->val);
}

static int min_op_sort(struct TreeNode **q, int head, int nlevel)
{
	struct elem *elems = malloc(nlevel * sizeof(*elems));
	for (int i = 0; i < nlevel; i++) {
		elems[i].val = q[head + i]->val;
		elems[i].idx = i;
	}
	qsort(elems, nlevel, sizeof(*elems), elem_cmp);
	int nswap = 0;
	for (int i = 0; i < nlevel; i++)
		while (elems[i].idx != i) {
			int idx = elems[i].idx;
			struct elem tmp = elems[i];
			elems[i] = elems[idx];
			elems[idx] = tmp;
			nswap++;
		}
	free(elems);
	return nswap;
}

int minimumOperations(struct TreeNode *root)
{
	struct TreeNode **q = malloc(100000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = root;
	int n_op = 0;
	while (head < tail) {
		int nlevel = tail - head;
		n_op += min_op_sort(q, head, nlevel);
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *cur = q[head++];
			if (cur->left)
				q[tail++] = cur->left;
			if (cur->right)
				q[tail++] = cur->right;
		}
	}
	free(q);
	return n_op;
}
