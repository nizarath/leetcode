int icmp(const void *a, const void *b)
{               
        int x = *(int *)a;
        int y = *(int *)b;
        return (x > y) - (x < y);
}

int arrayPairSum(int *nums, int n)
{
        qsort(nums, n, sizeof(int), icmp);
        int sum = 0;
        for (int i = 0; i < n; i += 2)
                sum += nums[i];
        return sum;
}

