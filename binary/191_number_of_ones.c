int hammingWeight(int n)
{
	int nones = 0;
	for (; n > 0; n >>= 1)
		nones += (n & 1);
	return nones;    
}
