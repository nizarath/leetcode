/* level order traversal must output only one (last) null */
bool isCompleteTree(struct TreeNode *root)
{
	struct TreeNode *queue[2000];
	int head = 0, tail = 0;
	bool seen_null = false;
	queue[tail++] = root;
	while (head < tail) {
		struct TreeNode *cur = queue[head++];
		if (!cur) {
			seen_null = true;
		} else {
			if (seen_null)
				return false;
			queue[tail++] = cur->left;
			queue[tail++] = cur->right;
		}
	}
	return true;
}
