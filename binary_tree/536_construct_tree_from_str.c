/* tree = val(left)(right) | val | val(left) | <nothing> */
struct TreeNode *do_deserialize(char *s, int len)
{
	if (len == 0)
		return NULL;
	struct TreeNode *node = malloc(sizeof(*node));
	node->left = NULL;
	node->right = NULL;
	int i, start, opened;
	sscanf(s, "%d%n", &node->val, &start);
	if (start == len)
		return node;
	opened = 1;
	for (i = ++start; opened > 0; i++)
		if (s[i] == '(')
			opened++;
		else if (s[i] == ')')
			opened--;
	node->left = do_deserialize(s + start, i - 1 - start);
	if (i >= len)
		return node;
	start = i + 1;
	opened = 1;
	for (i = start; opened > 0; i++)
		if (s[i] == '(')
			opened++;
		else if (s[i] == ')')
			opened--;
	node->right = do_deserialize(s + start, i - 1 - start);
	return node;
}

struct TreeNode *str2tree(char *s)
{
	return do_deserialize(s, strlen(s));
}
