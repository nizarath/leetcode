typedef struct {
	struct TreeNode *root;
} FindElements;

static void do_recover(struct TreeNode *root, int val)
{
	if (!root)
		return;
	root->val = val;
	do_recover(root->left, 2*val + 1);
	do_recover(root->right, 2*val + 2);
}

FindElements *findElementsCreate(struct TreeNode *t)
{
	FindElements *tree = malloc(sizeof(*tree));
	do_recover(t, 0);
	tree->root = t;
	return tree;
}

bool findElementsFind(FindElements *tree, int target)
{
	target++;
	/* bit is moving bitmask with one 1 */
	int bit = 1;
	while (bit <= (target >> 1))
		bit <<= 1;
	struct TreeNode *p = tree->root;
	for (bit >>= 1; bit > 0 && p; bit >>= 1)
		p = target & bit ? p->right : p->left;
	return p != NULL;
}

void findElementsFree(FindElements *tree)
{
	free(tree);
}
