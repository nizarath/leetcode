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
private:
TreeNode *do_lca(TreeNode *root, unordered_set<TreeNode *>& nodes)
{
	if (!root || nodes.count(root))
		return root;
	struct TreeNode *lres = do_lca(root->left, nodes);
	struct TreeNode *rres = do_lca(root->right, nodes);
	if (lres && rres)
		return root;
	if (lres && !rres)
		return lres;
	if (rres)
		return rres;
	return NULL;
}
public:
TreeNode *lowestCommonAncestor(TreeNode *root, vector<TreeNode*> &nodes)
{
	unordered_set<TreeNode *> set(nodes.begin(), nodes.end());
	return do_lca(root, set);
}
};
