static int do_pass_updates(int node, int n, char *flip, int inherit)
{       
	if (node > n)
		return 0;
	int val = flip[node] ^ inherit;
	return val + do_pass_updates(2*node, n, flip, val) +
			do_pass_updates(2*node + 1, n, flip, val);
}

int numberOfNodes(int n, int *q, int nq)
{
	char *flip = calloc(100001, 1);
	for (int i = 0; i < nq; i++)
		flip[q[i]] = 1 - flip[q[i]];
	int num = do_pass_updates(1, n, flip, 0);
	free(flip);
	return num;
}
