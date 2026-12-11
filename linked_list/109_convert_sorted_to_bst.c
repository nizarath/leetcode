/* conversion of sorted list to height-balanced btree */
/* uses O(N) time, O(logN) space from recur. stack/O(1) space */
static struct TreeNode *do_build(struct ListNode **head, int l, int r)
{
	struct TreeNode *lchild, *root;
	if (l > r)
		return NULL;
	int mid = l + (r - l) / 2;
	lchild = do_build(head, l, mid - 1);
	root = malloc(sizeof(*root));
	root->val = (*head)->val;
	root->left = lchild;
	*head = (*head)->next;
	root->right = do_build(head, mid + 1, r);
	return root;
}

struct TreeNode *sortedListToBST(struct ListNode *head)
{
	int count = 0;
	for (struct ListNode *cur = head; cur; cur = cur->next)
		count++;
	return do_build(&head, 0, count-1);
}
