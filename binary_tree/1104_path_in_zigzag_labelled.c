int *pathInZigZagTree(int label, int *nret)
{
	int lev = 0;
	for (int val = label; val > 0; val >>= 1)
		lev++; 
	int *res = malloc(20 * sizeof(int));
	int top = 0;
	for (; label > 0; lev--) {
		res[top++] = label;
		int nlevel = 1 << (lev - 1);
		int pos = label % nlevel;
		/* parent also mirrors hence no if (label % 2 == 0) */
		label = (nlevel - pos - 1) + nlevel; 
		label /= 2;
	}       
	for (int i = 0; i < top / 2; i++) {
		int tmp = res[i];
		res[i] = res[top - i - 1];
		res[top - i - 1] = tmp;
	}
	*nret = top;
	return res;
}
