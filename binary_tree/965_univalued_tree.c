static bool do_unival(struct TreeNode *root, int val)
{       
	if (!root)
		return true;
	return root->val == val && do_unival(root->left, val)
				&& do_unival(root->right, val);
}

bool isUnivalTree(struct TreeNode *root)
{       
	return root ? do_unival(root, root->val) : true;
}
