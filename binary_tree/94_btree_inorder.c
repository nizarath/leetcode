/* TODO: make without state (using cur pointer?) */
struct stack_el {
	struct TreeNode *node;
	int state;      /* see below */
};

int *inorderTraversal(struct TreeNode *root, int *n_ret)
{
	int *res = malloc(100 * sizeof(int));
	int res_top = 0;
	struct stack_el stack[100];
	int top = 0;
	stack[top++] = (struct stack_el){ root, 0 };
	while (top) {
		struct stack_el el = stack[--top];
		if (!el.node)
			continue;
		if (el.state == 0) {    /* first visited */
			stack[top++] = (struct stack_el){ el.node->right, 0 };
			stack[top++] = (struct stack_el){ el.node, 1 };
			stack[top++] = (struct stack_el){ el.node->left, 0 };
		} else
			res[res_top++] = el.node->val;
	}       
	*n_ret = res_top;
	return res;
}
