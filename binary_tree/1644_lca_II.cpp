/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
private:
TreeNode *do_lca(TreeNode *root, TreeNode *p, TreeNode *q, int *found)
{
        if (!root)
                return NULL;
        if (root == p || root == q)
                (*found)++;
        struct TreeNode *lres = do_lca(root->left, p, q, found);
        struct TreeNode *rres = do_lca(root->right, p, q, found);
        if (root == p || root == q)
            return root;
        if (lres && rres)
                return root;
        if (lres && !rres)
                return lres;
        if (rres)
                return rres;
        return NULL;
}
public:
TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
{               
        int found = 0;
        TreeNode *res = do_lca(root, p, q, &found);
        return found < 2 ? NULL : res;
}
};
