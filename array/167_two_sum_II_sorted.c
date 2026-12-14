int *twoSum(int *nums, int n, int target, int *n_ret)
{                       
        int *res = malloc(2 * sizeof(int));
        *n_ret = 2;
        for (int l = 0, r = n-1; l < r; ) {
                int sum = nums[l] + nums[r];
                if (sum == target) {
                        res[0] = l + 1;
                        res[1] = r + 1;
                        return res;
                }
                if (sum < target)
                        l++;
                else
                        r--;
        }
        *n_ret = 0;
        return NULL;
}

