typedef struct {
	struct TreeNode *nodes[2000];
	int size;
} CBTInserter;

/* array of nodes goes in level order */
CBTInserter *cBTInserterCreate(struct TreeNode *root)
{
	CBTInserter *ds = malloc(sizeof(*ds));
	ds->size = 0;
	ds->nodes[ds->size++] = root;
	for (int i = 0; i < ds->size; i++) {
		struct TreeNode *cur = ds->nodes[i];
		if (cur->left)
			ds->nodes[ds->size++] = cur->left;
		if (cur->right)
			ds->nodes[ds->size++] = cur->right;
	}
	return ds;
}

int cBTInserterInsert(CBTInserter *ds, int val)
{
	struct TreeNode *node = malloc(sizeof(*node));
	node->val = val;
	node->left = NULL;
	node->right = NULL;

	int idx = ds->size;
	ds->nodes[ds->size++] = node;

	struct TreeNode *parent = ds->nodes[(idx - 1) / 2];
	if (idx % 2 == 1)
		parent->left = node;
	else
		parent->right = node;

	return parent->val;
}

struct TreeNode *cBTInserterGet_root(CBTInserter *ds)
{
	return ds->nodes[0];
}

void cBTInserterFree(CBTInserter *ds)
{
	free(ds);
}
