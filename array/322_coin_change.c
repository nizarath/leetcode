/* requires dynamic programming rather than greedy approach
 * since taking few large pieces can leave many tiny ones
 *
 * otherwise 1,4,6 with amount of 8: will give 6 + 1 + 1,
 * while the smallest number of coins is for 4 + 4 (two)
 */
int coinChange(int *coins, int n, int amount)
{
        int inf = amount + 1;   /* not to overflow */
        int dp[amount + 1];

        dp[0] = 0;
        for (int i = 1; i <= amount; i++)
                dp[i] = inf;

        for (int i = 1; i <= amount; i++)
                for (int j = 0; j < n; j++) {
                        int c = coins[j];
                        if (c <= i && dp[i - c] + 1 < dp[i])
                                dp[i] = dp[i - c] + 1;
                }
        return (dp[amount] == inf) ? -1 : dp[amount];
}

