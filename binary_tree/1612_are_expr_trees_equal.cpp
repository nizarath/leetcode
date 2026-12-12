/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
void fill_freq(struct Node *node, int *freq)
{       
	if (!node)
		return;
	if (node->val == '+')
		freq[26]++;
	else
		freq[node->val - 'a']++;
	fill_freq(node->left, freq);
	fill_freq(node->right, freq);
}

public:
bool checkEquivalence(Node *root1, Node *root2)
{       
	int freq1[27] = { 0 };
	int freq2[27] = { 0 };
	fill_freq(root1, freq1);
	fill_freq(root2, freq2);
	return memcmp(freq1, freq2, sizeof(freq1)) == 0;
}
};
