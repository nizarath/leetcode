/* ----------- is list a path in btree? ------------ */

/* the whole list must be preserved */
bool dfs(struct ListNode *head, struct ListNode *cur, struct TreeNode *root)
{
	if (!cur)
		return true;
	if (!root)
		return false;
	if (root->val == cur->val &&
			(dfs(head, cur->next, root->left) ||
			 dfs(head, cur->next, root->right)))
		return true;
	if (cur == head)
		return  dfs(head, head, root->left) ||
			dfs(head, head, root->right);
	return false;
}

bool isSubPath(struct ListNode *head, struct TreeNode *root)
{
	return dfs(head, head, root);
}
