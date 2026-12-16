/* since k grows smaller, can do in place */
int removeDuplicates(int *nums, int n)
{       
        if (n == 0)
                return 0;
        int k = 1;
        for (int i = 1; i < n; i++)
                if (nums[i] != nums[i-1])
                        nums[k++] = nums[i];
        return k;
}

