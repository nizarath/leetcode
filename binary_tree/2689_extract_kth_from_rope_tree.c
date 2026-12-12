struct RopeTreeNode {
	int len;	/* in fact unused */
	char *val;
	struct RopeTreeNode *left;
	struct RopeTreeNode *right;
};

static void do_rope(struct RopeTreeNode *root, char *buf, int *top)
{
	if (!root)
		return;
	if (!root->left && !root->right) {
		int l = strlen(root->val);
		memcpy(buf + *top, root->val, l);
		*top += l;
		return;
	}
	do_rope(root->left, buf, top);
	do_rope(root->right, buf, top);
}

char getKthCharacter(struct RopeTreeNode *root, int k)
{
	char buf[10001];
	int top = 0;
	do_rope(root, buf, &top);
	return buf[k - 1];
}
