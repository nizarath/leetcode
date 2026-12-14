int search(int *nums, int n, int target)
{
        int l = 0, r = n - 1;
        while (l <= r) {
                int m = l + (r - l) / 2;
                if (nums[m] == target)
                        return m;

                /* check which half is sorted -- one guaranteed */
                if (nums[l] <= nums[m]) {       /* left */
                        if (nums[l] <= target && target <= nums[m])
                                r = m - 1;
                        else
                                l = m + 1;
                } else {
                        if (nums[m] <= target && target <= nums[r])
                                l = m + 1;
                        else
                                r = m - 1;
                }
        }
        return -1;
}

