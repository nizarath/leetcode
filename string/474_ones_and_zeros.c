/* ----------- buying maximum number of objects having m 0s and n 1s ------------- */
static void count_zeroes_ones(char *s, int *z, int *o)
{
        int nz = 0, no = 0;
        for (int i = 0; s[i]; i++)
                if (s[i] == '0')
                        nz++;
                else
                        no++;
        *z = nz;
        *o = no;
}

/* dynamic programming */
static short dp[101][101];

int findMaxForm(char **strs, int strsSize, int m, int n)
{
        memset(dp, 0, sizeof(dp));
        for (int i = 0; i < strsSize; i++) {
                int z, o;
                count_zeroes_ones(strs[i], &z, &o);
                for (int i = m; i >= z; i--)
                        for (int j = n; j >= o; j--)
                                if (dp[i - z][j - o] + 1 >= dp[i][j])
                                        dp[i][j] = dp[i - z][j - o] + 1;
        }
        return dp[m][n];
}

