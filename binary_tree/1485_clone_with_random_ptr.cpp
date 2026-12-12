/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     Node *left;
 *     Node *right;
 *     Node *random;
 *     Node() : val(0), left(nullptr), right(nullptr), random(nullptr) {}
 *     Node(int x) : val(x), left(nullptr), right(nullptr), random(nullptr) {}
 *     Node(int x, Node *left, Node *right, Node *random) : val(x), left(left), right(right), random(random) {}
 * };
 */

class Solution {
private:
NodeCopy *do_clone(Node *root, unordered_map<Node *, NodeCopy *>& htab)
{
	if (!root)
		return NULL;
	if (htab.count(root))
		return htab[root]; 
	NodeCopy *copy = (NodeCopy *)malloc(sizeof(*copy));
	copy->val = root->val;
	htab[root] = copy;
	copy->left = do_clone(root->left, htab);
	copy->right = do_clone(root->right, htab);
	copy->random = do_clone(root->random, htab);
	return copy;
}
public:
NodeCopy *copyRandomBinaryTree(Node *root)
{
	unordered_map<Node *, NodeCopy *> htab;
	return do_clone(root, htab);
}
};
