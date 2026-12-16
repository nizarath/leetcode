int icmp(const void *a, const void *b)
{
        int x = *(int *)a;
        int y = *(int *)b;
        return (x > y) - (x < y);
}

bool containsDuplicate(int *nums, int n)
{
        qsort(nums, n, sizeof(int), icmp);
        for (int i = 1; i < n; i++)
                if (nums[i] == nums[i-1])
                        return true;
        return false;
}
