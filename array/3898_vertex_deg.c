int *findDegrees(int **mat, int n, int *n_col, int *nret)
{
        int *res = calloc(n, sizeof(int));
        *nret = n;
        for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                        res[i] += mat[i][j];
        return res;
}

