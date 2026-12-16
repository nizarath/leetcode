int singleNumber(int *nums, int n)
{
        int el = 0;
        for (int i = 0; i < n; i++)
                el ^= nums[i];
        return el;
}

