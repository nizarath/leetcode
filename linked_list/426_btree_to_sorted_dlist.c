/* the list is circular, hence ltail->right will point to smallest
 * in the left subtree 
 */
/* returns the tail of circular list of current subtree */
/* TODO: a simpler solution with global prev connector and inorder traversal */
static struct Node *do_tree2dlist(struct Node *root)
{
	if (!root)
		return NULL;
	struct Node *ltail = do_tree2dlist(root->left);
	struct Node *rtail = do_tree2dlist(root->right);
	struct Node *head = ltail ? ltail->right : root;
	struct Node *tail = rtail ? rtail : root;
	if (ltail) {
		ltail->right = root;
		root->left = ltail;
	}
	if (rtail) {
		root->right = rtail->right;
		rtail->right->left = root;
	}
	head->left = tail;
	tail->right = head;
	return tail;
}

struct Node *treeToDoublyList(struct Node *root)
{
	if (!root)
		return NULL;
	return do_tree2dlist(root)->right;
}
