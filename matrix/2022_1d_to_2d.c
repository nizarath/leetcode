int **construct2DArray(int *original, int N, int m, int n, int *n_ret,
                int **n_ret_col)
{
        if (N != m * n) {
                *n_ret = 0;
                return NULL;
        }
        /* alloc mem */
        *n_ret = m;
        *n_ret_col = malloc(m * sizeof(int));
        for (int i = 0; i < m; i++)
                (*n_ret_col)[i] = n;
        int **M = malloc(m * sizeof(int *));
        for (int i = 0; i < m; i++)
                M[i] = malloc(n * sizeof(int));

        /* logic */
        for (int i = 0; i < m; i++)
                for (int j = 0; j < n; j++)
                        M[i][j] = original[n*i + j];
        return M;
}

