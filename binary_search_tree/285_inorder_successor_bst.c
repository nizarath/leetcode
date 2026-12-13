/* works on any binary tree, not only BST */
static void push(struct TreeNode *node, struct TreeNode **stack, int *top)
{
	for (; node; node = node->left)
		stack[(*top)++] = node;
}

static struct TreeNode *get_next(struct TreeNode **stack, int *top)
{
	if (*top == 0)
		return NULL;
	struct TreeNode *next = stack[--*top];
	push(next->right, stack, top);
	return next;
}

struct TreeNode *inorderSuccessor(struct TreeNode *root, struct TreeNode *p)
{
	struct TreeNode *stack[10000];
	int top = 0;
	push(root, stack, &top);
	for (struct TreeNode *node; node = get_next(stack, &top); )
		if (node == p)
			return get_next(stack, &top);
	return NULL;
}
