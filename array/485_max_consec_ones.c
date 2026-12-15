int findMaxConsecutiveOnes(int *nums, int n)
{
        int in_ones = 0;
        int max_ones = 0, cur_ones = 0;
        for (int i = 0; i < n; i++) {
                if (!in_ones && nums[i] == 1)
                        in_ones = 1;
                if (in_ones && nums[i] != 1) {
                        in_ones = 0;
                        if (cur_ones > max_ones)
                                max_ones = cur_ones;
                        cur_ones = 0;
                }
                if (nums[i] == 1)
                        cur_ones++;
        }
        if (in_ones && cur_ones > max_ones)
                max_ones = cur_ones;
        return max_ones;
}

