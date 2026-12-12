/* TODO: O(N) bst insert for skewed trees O(N^2) avoidance,
strtol for word gather ? */

/* ----------- serialize and deserialize BST ------------ */

static int do_serialize(struct TreeNode *root, char *s, int top)
{
	if (!root)
		return top;
	top += sprintf(s + top, "%d ", root->val);
	top = do_serialize(root->left, s, top);
	top = do_serialize(root->right, s, top);
	return top;
}

char *serialize(struct TreeNode *root)
{
	char *s = malloc(100000);
	int top = do_serialize(root, s, 0);
	s[top] = 0;
	return s;
}

static struct TreeNode *bst_insert(struct TreeNode *root, int n)
{
	if (root == NULL) {
		root = malloc(sizeof(*root));
		root->val = n;
		root->left = NULL;
		root->right = NULL;
	} else if (n < root->val) {
		root->left = bst_insert(root->left, n);
	} else if (n > root->val) {
		root->right = bst_insert(root->right, n);
	}
	return root;
}

static bool is_numeric(char c)
{
	return isdigit(c) || c == '-';
}

struct TreeNode *deserialize(char *s)
{
	struct TreeNode *root = NULL;
	char word[30];
	int top = 0;
	bool in_word = false;
	for (int i = 0; ; i++) {
		if (!in_word && is_numeric(s[i]))
			in_word = true;
		else if (in_word && !is_numeric(s[i])) {
			in_word = false;
			word[top] = 0;
			top = 0;
			root = bst_insert(root, atoi(word));
		}
		if (!s[i])
			break;
		if (in_word)
			word[top++] = s[i];
	}
	return root;
}
