/*	      1
 *	     / \
 *	    2-> 3
 *	   /     \
 *	  4       5
 *  here 4->next must be 5, cur walks on 2->3 layer sending
 *  5 to 4
 */
static struct Node *find_next(struct Node *cur)
{
	for (; cur; cur = cur->next) {
		if (cur->left)
			return cur->left;
		if (cur->right)
			return cur->right;
	}
	return NULL;
}

static void do_connect(struct Node *root, struct Node *next)
{
	if (!root)
		return;
	root->next = next;
	do_connect(root->right, find_next(next));
	do_connect(root->left, root->right ? root->right : find_next(next));
}

struct Node *connect(struct Node *root)
{
	do_connect(root, NULL);
	return root;
}
