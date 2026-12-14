int **imageSmoother(int **img, int m, int *n_val, int *nret, int **nret_col)
{
        int n = *n_val;
        int **res = malloc(m * sizeof(int *));
        *nret = m;
        *nret_col = malloc(m * sizeof(int));
        for (int i = 0; i < m; i++) {
                res[i] = malloc(n * sizeof(int));
                (*nret_col)[i] = n;
        }
        for (int r = 0; r < m; r++)
                for (int c = 0; c < n; c++) {
                        int sum = 0;
                        int count = 0;
                        for (int dr = -1; dr <= 1; dr++)
                                for (int dc = -1; dc <= 1; dc++) {
                                        int nr = r + dr;
                                        int nc = c + dc;
                                        if (nr >= 0 && nr < m &&
                                                nc >= 0 && nc < n) {
                                                sum += img[nr][nc];
                                                count++;
                                        }
                                }
                        res[r][c] = sum / count;
                }
        return res;
}

