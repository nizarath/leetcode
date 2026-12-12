/* inorder traversal, prev is previously visited;
 * swap happened either between nearby or far nodes,
 * the code below handles both similarly
 */

struct state {
	struct TreeNode *node1;
	struct TreeNode *node2;
	struct TreeNode *prev;
	bool done;      /* just optimizer for very large BST */
};

static void do_recover(struct TreeNode *root, struct state *st)
{
	if (!root || st->done)
		return;
	do_recover(root->left, st);
	if (st->done)
		return;
	if (st->prev && st->prev->val > root->val)
		if (!st->node1) {
			st->node1 = st->prev;
			st->node2 = root;
		} else {	/* far case, second misalign */
			st->node2 = root;
			st->done = true;
			return;
		}
	st->prev = root;
	do_recover(root->right, st);
}

void recoverTree(struct TreeNode *root)
{
	struct state st = { NULL, NULL, NULL, false };
	do_recover(root, &st);
	int tmp = st.node1->val;
	st.node1->val = st.node2->val;
	st.node2->val = tmp;
}
