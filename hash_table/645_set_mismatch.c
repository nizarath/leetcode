int *findErrorNums(int *nums, int n, int *n_ret)
{
        int *freq = calloc(n, sizeof(int));
        for (int i = 0; i < n; i++)
                freq[nums[i]-1]++;
        int missed, extra;
        for (int i = 0; i < n; i++)
                if (freq[i] == 0)
                        missed = i + 1;
                else if (freq[i] == 2)
                        extra = i + 1;
        free(freq);
        int *res = malloc(2 * sizeof(int));
        res[0] = extra;
        res[1] = missed;
        *n_ret = 2;
        return res;
}

