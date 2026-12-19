/* 2 is marker "already marked as non-isolated" */
int countServers(int **grid, int m, int *_n)
{
        int n = *_n;
        for (int i = 0; i < m; i++)
                for (int j = 0; j < n; j++) {
                        if (grid[i][j] != 1)
                                continue;
                        for (int k = 0; k < n; k++)
                                if (grid[i][k] && k != j) {
                                        grid[i][k] = 2;
                                        grid[i][j] = 2;
                                }
                        for (int k = 0; k < m; k++)
                                if (grid[k][j] && k != i) {
                                        grid[k][j] = 2;
                                        grid[i][j] = 2;
                                }
                }
        int total = 0;
        for (int i = 0; i < m; i++)
                for (int j = 0; j < n; j++)
                        if (grid[i][j] == 2)
                                total++;
        return total;
}

