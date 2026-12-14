/* one degree array instead of out and in is enough given the
 * constraints (0 or 1 judges)
 */
int findJudge(int n, int **trust, int ntrust, int *ntrust_col)
{
        if (ntrust < n - 1)
                return -1;
        int deg[n + 1]; 
        memset(deg, 0, sizeof(deg));
        for (int i = 0; i < ntrust; i++) {
                deg[trust[i][0]]--;
                deg[trust[i][1]]++;
        }
        int judge = -1;
        for (int i = 1; i <= n; i++)
                if (deg[i] == n-1) {
                        if (judge != -1)
                                return -1;
                        judge = i;
                }
        return judge;
}

