static void str_rev(char *s, int len)
{
	for (int i = 0; i < len/2; i++) {
		char b = s[i];
		s[i] = s[len-i-1];
		s[len-i-1] = b;
	}
}

#define MAX_S	   8501

static void do_smallest(struct TreeNode *root, char *min_s, char *s, int top)
{
	if (!root)
		return;
	s[top++] = root->val + 'a';
	if (!root->left && !root->right) {
		char temp[MAX_S];
		memcpy(temp, s, top);
		temp[top] = 0;
		str_rev(temp, top);
		if (!min_s[0] || strcmp(temp, min_s) < 0)
			strcpy(min_s, temp);
		return;
	}
	do_smallest(root->left, min_s, s, top);
	do_smallest(root->right, min_s, s, top);
}

char *smallestFromLeaf(struct TreeNode *root)
{
	char s[MAX_S], *min_s = malloc(MAX_S);
	min_s[0] = 0;
	do_smallest(root, min_s, s, 0);
	return min_s;
}
