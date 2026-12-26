/*
 * TODO: very hard task requiring more explanation
 */
bool splitArraySameAverage(int *nums, int n)
{
        if (n <= 1)
                return false;
        int S = 0;
        for (int i = 0; i < n; i++)
                S += nums[i];

        int valid_k[16];        /* since n<=30, n/2<=15 */
        int valid_sum[16];
        int nvalid = 0;
        int max_k = 0;

        /* average equality means sum(part)/k = S/n */
        for (int k = 1; k <= n / 2; k++)
                if ((S * k) % n == 0) {
                        valid_k[nvalid] = k;
                        valid_sum[nvalid] = (S * k) / n;
                        nvalid++;
                        max_k = k;
                }

        if (nvalid == 0)
                return false;

        /* dp[k][s] means some k elements of nums add up to s */ 
        bool (*dp)[S + 1] = calloc(max_k + 1, sizeof(*dp));
        dp[0][0] = true;

        /* backwards not to count twice */
        for (int i = 0; i < n; i++) {
                int x = nums[i];
                for (int k = max_k; k >= 1; k--)
                        for (int s = S; s >= x; s--)
                                if (dp[k-1][s-x])
                                        dp[k][s] = true;
        }

        bool ans = false;
        for (int i = 0; i < nvalid; i++)
                if (dp[valid_k[i]][valid_sum[i]]) {
                        ans = true;
                        break;
                }
        free(dp);
        return ans;
}

