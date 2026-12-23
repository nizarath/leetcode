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

class Solution {
public:
Node *cloneTree(Node *root)
{
        if (!root)
                return NULL;
        Node *copy = new Node(root->val);
        int nchild = root->children.size();
        for (int i = 0; i < nchild; i++)
                copy->children.push_back(cloneTree(root->children[i]));
        return copy;
}
};
