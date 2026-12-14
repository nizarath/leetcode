int removeDuplicates(int *nums, int n)
{
        int top = 0;
        for (int i = 0; i < n; ) {
                int val = nums[i];
                nums[top++] = val;
                int j;
                for (j = i + 1; j < n && nums[j] == val; j++)
                        if (j == i + 1)
                                nums[top++] = val;
                i = j;
        }
        return top;
}

