/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
struct TreeNode* correctBinaryTree(struct TreeNode *root)
{
#define NMAX    10000
	struct qnode {
		struct TreeNode *node;
		struct TreeNode *par;
	};
	struct qnode *q = (struct qnode *)malloc(NMAX * sizeof(*q));
	int head = 0, tail = 0;
	q[tail++] = (struct qnode){ root, NULL };
	while (head < tail) {
		int n = tail - head;
		/* specific for this task */
		for (int i = 0; i < n; i++) {
			struct qnode cur = q[head + i];
			if (!cur.node->right)
				continue;
			for (int j = i + 1; j < n; j++) {
				if (cur.node->right != q[head + j].node)
					continue;
				if (cur.par->left == cur.node)
					cur.par->left = NULL;
				else
					cur.par->right = NULL;
				free(q);
				return root;
			}
		}
		/* general */
		for (int i = 0; i < n; i++) {
			struct qnode cur = q[head++];
			if (cur.node->left)
				q[tail++] = (struct qnode){ cur.node->left, cur.node };
			if (cur.node->right)
				q[tail++] = (struct qnode){ cur.node->right, cur.node };
		}
	}
	free(q);
	return root;
#undef NMAX
}
};
