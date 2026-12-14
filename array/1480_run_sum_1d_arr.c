int *runningSum(int *nums, int n, int *n_ret)
{
        int *res = calloc(n, sizeof(int));
        *n_ret = n;
        res[0] = nums[0];
        for (int i = 1; i < n; i++) 
                res[i] = res[i-1] + nums[i];
        return res;
}

