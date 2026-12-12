static void do_gather_leaves(struct TreeNode *root, int *leaves, int *nleaves)
{
	if (!root)
		return;
	if (!root->left && !root->right) {
		leaves[*nleaves] = root->val;
		(*nleaves)++;
		return;
	}
	do_gather_leaves(root->left, leaves, nleaves);
	do_gather_leaves(root->right, leaves, nleaves);
}

bool leafSimilar(struct TreeNode *root1, struct TreeNode *root2)
{
	int leaves1[200], leaves2[200];
	int nleaves1 = 0, nleaves2 = 0;
	do_gather_leaves(root1, leaves1, &nleaves1);
	do_gather_leaves(root2, leaves2, &nleaves2);
	if (nleaves1 != nleaves2)
		return false;
	return !memcmp(leaves1, leaves2, nleaves1 * sizeof(int));
}
