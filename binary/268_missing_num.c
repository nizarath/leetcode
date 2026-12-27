int missingNumber(int *nums, int n)
{
        int full = n*(n+1)/2;
        int sum = 0;
        for (int i = 0; i < n; i++)
                sum += nums[i];
        return full - sum;
}

