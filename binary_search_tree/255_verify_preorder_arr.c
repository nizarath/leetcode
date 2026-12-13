static bool do_verify(int *pre, int l, int r)
{
	if (l >= r)
		return true;
	int i;
	for (i = l + 1; i <= r && pre[i] < pre[l]; i++)
		;
	int mid = i;
	for (i = mid + 1; i <= r; i++)
		if (pre[i] < pre[l])
			return false;
	return do_verify(pre, l + 1, mid - 1) && do_verify(pre, mid, r);
}

bool verifyPreorder(int *pre, int npre)
{
	return do_verify(pre, 0, npre - 1);
}
