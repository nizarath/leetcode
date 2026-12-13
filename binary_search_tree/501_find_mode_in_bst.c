/* TODO: without extra space */

#define OFFSET	  100000
#define N	       200001
static int freq[N];

static void do_find(struct TreeNode *root)
{
	if (!root)
		return;
	freq[root->val + OFFSET]++;
	do_find(root->left);
	do_find(root->right);
}

int *findMode(struct TreeNode *root, int *nret)
{
	memset(freq, 0, sizeof(freq));
	do_find(root);
	int max = 0;
	for (int i = 0; i < N; i++)
		if (freq[i] > max)
			max = freq[i];
	int nmax = 0;
	for (int i = 0; i < N; i++)
		if (freq[i] == max)
			nmax++;
	*nret = nmax;
	int *res = malloc(nmax * sizeof(int));
	int top = 0;
	for (int i = 0; i < N; i++)
		if (freq[i] == max)
			res[top++] = i - OFFSET;
	return res;
}
