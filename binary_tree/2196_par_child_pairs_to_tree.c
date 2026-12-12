/* ---------------- creating btree from description -------------- */
/* the main challenge is account for subtrees created separately 
 * and then merged into common ancestor -- subtree roots must be tracked,
 * and 2nd array is also needed to mark "already created" to avoid situations
 * when node is not root anymore, but exists as subtree of some other subtree 
 * and avoid second allocation */
/* in fact, that design removes any need for bst_find */

static void bst_insert(struct TreeNode **nodes, bool *is_root, int par, int chld, int is_left)
{
	if (!nodes[par]) {
		nodes[par] = calloc(1, sizeof(struct TreeNode));
		nodes[par]->val = par;
		is_root[par] = true;
	}
	if (!nodes[chld]) {
		nodes[chld] = calloc(1, sizeof(struct TreeNode));
		nodes[chld]->val = chld;
	}
	if (is_left)
		nodes[par]->left = nodes[chld];
	else
		nodes[par]->right = nodes[chld];
	is_root[chld] = false;
}

/* each desc[i] = { node, child, is_lef } */
struct TreeNode *createBinaryTree(int **desc, int ndesc, int *ignored)
{
#define NNODES	  100000
	struct TreeNode *nodes[NNODES + 1] = { 0 };
	bool is_root[NNODES + 1] = { false };
	for (int i = 0; i < ndesc; i++)
		bst_insert(nodes, is_root, desc[i][0], desc[i][1], desc[i][2]);
	for (int i = 0; i < NNODES + 1; i++)
		if (is_root[i])
			return nodes[i];
	/* should not happen */
	return NULL;
}
