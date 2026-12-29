static int n_ones(int n)
{
        int nones = 0;
        for (; n > 0; n >>= 1)
                nones += (n & 1);
        return nones;
}

int sumIndicesWithKSetBits(int *nums, int n, int k)
{
        int sum = 0;
        for (int i = 0; i < n; i++)
                if (n_ones(i) == k)
                        sum += nums[i];
        return sum;
}   
