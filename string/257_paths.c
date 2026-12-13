/**
 * Note: The returned array must be malloced, assume caller calls free().
 *
 * number of nodes is <=100, and format of output is 'N->M', with longest value being "-100"
 *
 * number of paths = number of leaves at most is 100, and each has maximum 600 size
 */
#define NMAX    100
static char **paths;
static int next;

static void tree_walk(struct TreeNode *root, char *path)
{
	if (!root)
		return;
	char token[10];
	sprintf(token, "%d", root->val);
	strcat(path, token);
	if (!(root->left || root->right)) {
		paths[next++] = strdup(path);
		return;
	}
	int len = strlen(path);
	if (root->left) {
		strcpy(path + len, "->");
		tree_walk(root->left, path);
	}
	if (root->right) {
		strcpy(path + len, "->");
		tree_walk(root->right, path);
	}
}

char **binaryTreePaths(struct TreeNode *root, int *ret_n)
{
	next = 0;
	paths = malloc(sizeof(char *) * NMAX);
	char path[NMAX * 6];
	path[0] = 0;
	tree_walk(root, path);
	*ret_n = next;
	return paths;
}
