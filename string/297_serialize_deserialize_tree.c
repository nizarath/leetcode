/* ----------------- serialize/deserialize btree --------------- */
static char t2s[160000];
static int t2s_top = 0;

/* serializing:
 * L	    R
 * NULL	 NULL	    ()()
 * NULL	 no-NULL	 ()(right rec)
 * no-NULL      NULL	    (left rec)()
 * no-NULL      no-NULL	 (left rec)(right rec)
 */
static void do_serialize(struct TreeNode *node)
{
#define OPENPAR()	       t2s[t2s_top++] = '(';
#define CLOSEPAR()	      t2s[t2s_top++] = ')';
	if (node == NULL)
		return;
	t2s_top += sprintf(t2s + t2s_top, "%d", node->val);
	if (!node->left && !node->right) {
		OPENPAR();
		CLOSEPAR();
		OPENPAR();
		CLOSEPAR();
	} else if (!node->left && node->right) {
		OPENPAR();
		CLOSEPAR();
		OPENPAR();
		do_serialize(node->right);
		CLOSEPAR();
	} else if (node->left && !node->right) {
		OPENPAR();
		do_serialize(node->left);
		CLOSEPAR();
		OPENPAR();
		CLOSEPAR();
	} else if (node->left && node->right) {
		OPENPAR();
		do_serialize(node->left);
		CLOSEPAR();
		OPENPAR();
		do_serialize(node->right);
		CLOSEPAR();
	}
#undef OPENPAR
#undef CLOSEPAR
}

char *serialize(struct TreeNode *root)
{
	t2s_top = 0;
	do_serialize(root);
	t2s[t2s_top] = 0;
	return strdup(t2s);
}

/* tree = val(tree)(tree) | <nothing> */
struct TreeNode *do_deserialize(char *s, int len)
{
	if (len == 0)
		return NULL;
	struct TreeNode *node = malloc(sizeof(*node));
	int i, start, opened;
	sscanf(s, "%d", &node->val);
	for (start = 0; s[start] != '('; start++)
		;
	opened = 1;
	for (i = ++start; opened > 0; i++)
		if (s[i] == '(')
			opened++;
		else if (s[i] == ')')
			opened--;
	node->left = do_deserialize(s + start, i - 1 - start);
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

struct TreeNode *deserialize(char *s)
{
	return do_deserialize(s, strlen(s));
}
