int findLengthOfLCIS(int *nums, int n)
{
        int max_len = 0;
        int cur_len = 1;
        for (int i = 1; i < n; i++) {
                if (nums[i] <= nums[i-1]) {
                        if (cur_len > max_len)
                                max_len = cur_len;
                        cur_len = 0;
                }
                cur_len++;
        }
        return cur_len > max_len ? cur_len : max_len;
}
