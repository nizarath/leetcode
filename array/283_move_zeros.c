void moveZeroes(int *nums, int n)
{
        int p = 0;      /* pointer for non-zero only */
        for (int i = 0; i < n; i++)
                if (nums[i])
                        nums[p++] = nums[i];
        for (; p < n; p++)
                nums[p] = 0;
}

