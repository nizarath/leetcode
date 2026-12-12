static struct TreeNode *do_insert(struct TreeNode *root, int val)
{       
	if (!root || root->val < val) {
		struct TreeNode *node = malloc(sizeof(*node));
		node->val = val;
		node->left = root;
		node->right = NULL;
		return node;
	}
	root->right = do_insert(root->right, val);
	return root;
}

struct TreeNode *insertIntoMaxTree(struct TreeNode *root, int val)
{       
	return do_insert(root, val);
}
