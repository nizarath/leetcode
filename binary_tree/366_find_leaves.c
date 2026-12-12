struct leaves {
	int **lev;      /* pointers to final arrays */
	int *lev_n;     /* lengths of them */
	int nlev;       /* their actual count */
};

static int do_leaves(struct TreeNode *root, struct leaves *lv)
{
	if (!root)
		return -1;      /* new_lev for leaves will be 0 */
	int llev = do_leaves(root->left, lv);
	int rlev = do_leaves(root->right, lv);
	int new_lev = (llev > rlev ? llev : rlev) + 1;
	if (!lv->lev[new_lev])
		lv->lev[new_lev] = malloc(100 * sizeof(int));
	if (new_lev + 1 > lv->nlev)
		lv->nlev = new_lev + 1;
	int lev_top = lv->lev_n[new_lev]++;
	lv->lev[new_lev][lev_top] = root->val;
	return new_lev;
}       

int **findLeaves(struct TreeNode *root, int *nret, int **nret_col)
{
	struct leaves leaves;
	leaves.lev = calloc(100, sizeof(int *));
	leaves.lev_n = calloc(100, sizeof(int));
	leaves.nlev = 0;
	do_leaves(root, &leaves);
	*nret = leaves.nlev;
	*nret_col = leaves.lev_n;
	return leaves.lev;
}
