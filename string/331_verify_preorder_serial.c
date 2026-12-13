bool isValidSerialization(char *preorder)
{
	int nslots = 1;
	for (int i = 0; preorder[i]; i++) {
		if (preorder[i] == ',')
			continue;
		if (--nslots < 0)
			return false;
		if (preorder[i] != '#') {
			nslots += 2;
			while (preorder[i] != ',' && preorder[i])
				i++;
			i--;
		}
	}
	return nslots == 0;
}
