/* the idea is BFS + remembering index to account for null middle nodes */
struct el {
	struct TreeNode *node;
	long long pos;  /* in the level */
};

int widthOfBinaryTree(struct TreeNode *root)
{
	struct el *q = malloc(3000 * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = (struct el){ root, 0 };
	int max_width = 0;
	while (head < tail) {
		int n = tail - head;
		unsigned long long start_pos = q[head].pos, last_pos = start_pos;
		for (int i = 0; i < n; i++) {
			struct el el = q[head++];
			last_pos = el.pos;
			unsigned long long idx = el.pos - start_pos;
			if (el.node->left) {
				struct el new = {el.node->left, 2 * idx };
				q[tail++] = new;
			}
			if (el.node->right) { 
				struct el new = {el.node->right, 2 * idx + 1 };
				q[tail++] = new;
			}
		}
		if (last_pos - start_pos + 1 > max_width)
			max_width = last_pos - start_pos + 1;
	}
	free(q);
	return max_width;
}
