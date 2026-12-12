/* ----------------------- construct string from binary tree --------------- */
static char str[160000];
static int top = 0;

/* writing rules according to task:
 * L	    R
 * NULL	 NULL	    ""
 * NULL	 no-NULL	 "()(right recursion)"
 * no-NULL      NULL	    "(left recursion)"
 * no-NULL      no-NULL	 "(left rec)(right rec)"
 */
static void do_tree2str(struct TreeNode *node)
{
#define OPENPAR()	       str[top++] = '(';
#define CLOSEPAR()	      str[top++] = ')';
	if (node == NULL)
		return;
	top += sprintf(str + top, "%d", node->val);
	if (!node->left && node->right) {
		OPENPAR();
		CLOSEPAR();
		OPENPAR();
		do_tree2str(node->right);
		CLOSEPAR();
	} else if (node->left && !node->right) {
		OPENPAR();
		do_tree2str(node->left);
		CLOSEPAR();
	} else if (node->left && node->right) {
		OPENPAR();
		do_tree2str(node->left);
		CLOSEPAR();
		OPENPAR();
		do_tree2str(node->right);
		CLOSEPAR();
	}
#undef OPENPAR
#undef CLOSEPAR
}

char *tree2str(struct TreeNode *root)
{
	top = 0;
	do_tree2str(root);
	str[top] = 0;
	return strdup(str);
}
