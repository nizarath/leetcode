/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
	val = _val;
    }

    Node(int _val, vector<Node*> _children) {
	val = _val;
	children = _children;
    }
};
*/

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:
// Encodes an n-ary tree to a binary tree.
TreeNode *encode(Node *root)
{
	if (!root)
		return NULL;
	TreeNode *broot = new TreeNode(root->val);      /* left/right = NULL */
	struct TreeNode **p = &broot->left;
	for (int i = 0; i < root->children.size(); i++) {
		*p = encode(root->children[i]);
		p = &(*p)->right;
	}
	return broot;
}

// Decodes your binary tree to an n-ary tree.
Node *decode(TreeNode *broot)
{
	if (!broot)
		return NULL;
	Node *root = new Node(broot->val);
	for (TreeNode *p = broot->left; p; p = p->right) {
		Node *child = decode(p);
		root->children.push_back(child);
	}
	return root;
}
};
