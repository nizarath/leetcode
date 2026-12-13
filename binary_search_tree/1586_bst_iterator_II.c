/* ---------------- binary search tree iterator II ---------------- */

/*TODO: so far assumes binary tree does not change between calls to iterator API */
/* the whole stack design relies on it */

typedef struct {
	struct TreeNode *stack[100000];
	int top;
	int vals[100000];
	int cnt;	/* to left and including the iterator */
	int nval;
} BSTIterator;

static void push(BSTIterator *it, struct TreeNode *node)
{
	while (node) {
		it->stack[it->top++] = node;
		node = node->left;
	}
}

BSTIterator *bSTIteratorCreate(struct TreeNode *root)
{
	BSTIterator *it = malloc(sizeof(*it));
	it->top = 0;
	it->cnt = 0;
	it->nval = 0;
	push(it, root);
	return it;
}

bool bSTIteratorHasNext(BSTIterator *it)
{
	return it->cnt < it->nval || it->top > 0;
}

int bSTIteratorNext(BSTIterator *it)
{
	if (it->cnt == it->nval) {
		struct TreeNode *cur = it->stack[--it->top];
		push(it, cur->right);
		it->vals[it->nval++] = cur->val;
	}
	return it->vals[it->cnt++];
}

bool bSTIteratorHasPrev(BSTIterator *it)
{
	return it->cnt > 1;
}

int bSTIteratorPrev(BSTIterator *it)
{
	it->cnt--;      /* iterator back */
	return it->vals[it->cnt - 1];   /* its idx */
}

void bSTIteratorFree(BSTIterator *it)
{
	free(it);
}
