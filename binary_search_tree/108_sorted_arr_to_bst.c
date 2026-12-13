/*----------------------- convert sorted array to btree ------------- */
/* the interesting issue here is that there are 2 recursions -- lower-level
 * for bst_insert (by BST design) and upper-level for divide-and-conquer approach
 * (simple loop with l++,r--,m=(l+r)/2 will not work as m will be same 
 */
static struct TreeNode *bst_insert(struct TreeNode *root, int n)
{
	if (root == NULL) {
		root = malloc(sizeof(*root));
		root->val = n;
		root->left = NULL;
		root->right = NULL;
	} else if (n < root->val) {
		root->left = bst_insert(root->left, n);
	} else if (n > root->val) {
		root->right = bst_insert(root->right, n);
	}
	return root;
}

static struct TreeNode *do_sortedArrayToBST(int *nums, int n)
{
	if (n <= 0)
		return NULL;
	int m = n / 2;
	struct TreeNode *root = bst_insert(NULL, nums[m]);
	root->left = do_sortedArrayToBST(nums, m);
	root->right = do_sortedArrayToBST(nums + m + 1, n - m - 1);
	return root;
}

struct TreeNode *sortedArrayToBST(int *nums, int n)
{
	return do_sortedArrayToBST(nums, n);
}
