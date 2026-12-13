/* --------------------- strange printer ------------------- */
/* unlike task with zeroes and ones, here dp[i][j] is not updated
 * (there it was "number of items could be bought for items seen so far),
 * after it is first computed (except in the same procedure, in loop 
 * trying to check if such byte already was printed, see below).
 * Subsequent steps compute newer i,j values.
 *
 * dp[i][j] means number of turns to independently print
 * substring [i,j] in resulting string from scratch
 */
int strangePrinter(char *s)
{
        /* squeeze neighbouring duplicates, optimization not 
         * influencing the result
         */
        char comp[101];
        int n = 0;
        for (int i = 0; s[i]; i++)
                if (n == 0 || s[i] != comp[n - 1])
                        comp[n++] = s[i];
        /* base -- substrings of length 1 */
        int dp[101][101] = { 0 };
        for (int i = 0; i < n; i++)
                dp[i][i] = 1;
        /* all substring lengths [2;n] in increasing order, using previously
         * computed 
         */
        for (int len = 2; len <= n; len++)
                /* sliding all possible substrings of this len */
                for (int i = 0; i <= n - len; i++) {
                        int j = i + len - 1;
                        /* first byte printed alone */
                        dp[i][j] = 1 + dp[i+1][j];
                        /* OR it is printed together with some k,
                         * then we print above it to left and to right */
                        for (int k = i + 1; k <= j; k++)
                                if (comp[k] == comp[i]) {
                                        int nright = (k+1<=j) ? dp[k+1][j] : 0;
                                        if (dp[i][k-1] + nright < dp[i][j])
                                                dp[i][j] = dp[i][k-1] + nright;
                                }
                }
        return dp[0][n-1];
}

