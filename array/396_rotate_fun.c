/*
 * no rotation of array, instead 
 * F(k) = F(k-1) + sum - n*nums[n-k]
 *
 * (each rotation causes adding of sum due to increased multipliers,
 * with full drop for n of last value)
 */
int maxRotateFunction(int *nums, int n)
{
        long long sum = 0, f = 0;
        for (int i = 0; i < n; i++) {
                sum += nums[i];
                f += (long long)i * nums[i];
        }
 
        long long max_f = f;
        for (int k = 1; k < n; k++) {
                f += sum - (long long)n * nums[n - k];
                if (f > max_f)
                        max_f = f;
        }
        return (int)max_f;
}

