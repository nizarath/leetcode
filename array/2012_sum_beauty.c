int sumOfBeauties(int *nums, int n)
{
        int *prefix_max = malloc(n * sizeof(int));
        int *suffix_min = malloc(n * sizeof(int));
        /* prefix[i] = max of nums [0..i-1] */
        prefix_max[1] = nums[0];
        for (int i = 2; i < n - 1; i++)
                prefix_max[i] = (nums[i-1] > prefix_max[i-1]) ?
                                 nums[i-1] : prefix_max[i-1];
        /* suffix[i] = min of nums [i+1..n-1] */
        suffix_min[n - 2] = nums[n - 1];
        for (int i = n - 3; i >= 1; i--)
                suffix_min[i] = (nums[i+1] < suffix_min[i+1]) ?
                                 nums[i+1] : suffix_min[i+1];

        /* efficient logic */
        int sum = 0;
        for (int i = 1; i <= n-2; i++)
                if (prefix_max[i] < nums[i] && nums[i] < suffix_min[i])
                        sum += 2;
                else if (nums[i-1] < nums[i] && nums[i] < nums[i+1])
                        sum++;
        free(prefix_max);
        free(suffix_min);
        return sum;
}

