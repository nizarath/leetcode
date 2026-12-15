int pivotIndex(int *nums, int n)
{
        int *left_sum = malloc(n * sizeof(int));
        int *right_sum = malloc(n * sizeof(int));
        left_sum[0] = 0;
        right_sum[n - 1] = 0;
        for (int i = 1; i < n; i++) 
                left_sum[i] = left_sum[i-1] + nums[i-1];
        for (int i = n - 2; i >= 0; i--)
                right_sum[i] = right_sum[i+1] + nums[i+1];
        for (int i = 0; i < n; i++)
                if (left_sum[i] == right_sum[i]) {
                        free(left_sum);
                        free(right_sum);
                        return i;
                }      
        free(left_sum);
        free(right_sum);
        return -1;
}

