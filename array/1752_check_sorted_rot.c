bool check(int *nums, int n)
{
        int nlarger = 0;
        for (int i = 0; i < n; i++)
                if (nums[i] > nums[(i + 1) % n])
                        nlarger++;
        return nlarger <= 1;
}
