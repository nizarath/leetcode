/* ---------------- binary search tree iterator ---------------- */

/*TODO: so far assumes binary tree does not change between calls to iterator API */
/* the whole stack design relies on it */

typedef struct {
	struct TreeNode *stack[100000];
	int top;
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
	push(it, root);
	return it;
}

int bSTIteratorNext(BSTIterator *it)
{
	struct TreeNode *cur = it->stack[--it->top];
	push(it, cur->right);
	return cur->val;
}

bool bSTIteratorHasNext(BSTIterator *it)
{
	return it->top > 0;
}

void bSTIteratorFree(BSTIterator *it)
{
	free(it);
}
