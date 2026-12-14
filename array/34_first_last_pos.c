static int find_bound(int *nums, int n, int target, int first)
{
        int l = 0, r = n - 1;
        int bound = -1;
        while (l <= r) {
                int m = l + (r - l) / 2;
                if (nums[m] == target) {
                        bound = m;
                        if (first)
                                r = m - 1;
                        else
                                l = m + 1;
                } else if (nums[m] > target)
                        r = m - 1;
                else
                        l = m + 1;
        }
        return bound;
}

int *searchRange(int *nums, int n, int target, int *nret)
{
        int *res = malloc(2 * sizeof(int));
        *nret = 2;
        int low = find_bound(nums, n, target, 1);
        if (low == -1) {
                res[0] = -1;
                res[1] = -1;
                return res;
        }
        int high = find_bound(nums, n, target, 0);
        if (high == -1) {
                res[0] = -1;
                res[1] = -1;
                return res;
        }
        res[0] = low;
        res[1] = high;
        return res;
}

