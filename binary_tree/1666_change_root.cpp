/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* parent;
};
*/

class Solution {
public:
Node *flipBinaryTree(Node *root, Node *leaf)
{
	Node *prev = NULL;
	for (Node *cur = leaf; cur != root; ) {
		Node *next = cur->parent;
		cur->parent = prev;
		if (next->left == cur)
			next->left = NULL;
		else
			next->right = NULL;
		if (cur->left)
			cur->right = cur->left;
		cur->left = next;
		prev = cur;
		cur = next;
	}
	root->parent = prev;
	return leaf;
}
};
