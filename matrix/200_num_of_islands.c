static void dfs(int r, int c, int m, int n, char **grid)
{
        if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == '0')
                return;
        grid[r][c] = '0';
        dfs(r + 1, c, m, n, grid);
        dfs(r - 1, c, m, n, grid);
        dfs(r, c + 1, m, n, grid);
        dfs(r, c - 1, m, n, grid);
}

int numIslands(char **grid, int m, int *n_col)
{
        int n = *n_col;
        int nisl = 0;
        for (int r = 0; r < m; r++)
                for (int c = 0; c < n; c++)
                        if (grid[r][c] == '1') {
                                nisl++;
                                dfs(r, c, m, n, grid);
                        }
        return nisl;
}

