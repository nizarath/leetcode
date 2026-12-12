#define EMPTY_NODE      -2000
#define NOT_UNIVAL      -3000

static int do_count(struct TreeNode *root, int *cnt)
{
	if (!root)
		return EMPTY_NODE;      /* != any root->val */
	if (!root->left && !root->right) {
		(*cnt)++;
		return root->val;
	}
	int lval = do_count(root->left, cnt);
	int rval = do_count(root->right, cnt);
	if ((lval == EMPTY_NODE || lval == root->val) && 
	    (rval == EMPTY_NODE || rval == root->val)) {
		(*cnt)++;
		return root->val;
	}
	return NOT_UNIVAL;
}

int countUnivalSubtrees(struct TreeNode *root)
{
	int cnt = 0;
	do_count(root, &cnt);
	return cnt;
}
