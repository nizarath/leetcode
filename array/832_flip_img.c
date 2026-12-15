int **flipAndInvertImage(int **image, int n, int *_n_col, int *n_ret,
                         int **n_ret_col)
{
        /* alloc */
        *n_ret = n;
        *n_ret_col = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++)
                (*n_ret_col)[i] = n;
        int **res = malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++)
                res[i] = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                        res[i][j] = image[i][j];

        /* logic */
        for (int i = 0; i < n; i++) {
                for (int j = 0; j < n/2; j++) {
                        int b = res[i][j];
                        res[i][j] = res[i][n-j-1];
                        res[i][n-j-1] = b;
                }
                for (int j = 0; j < n; j++)
                        res[i][j] = 1 - res[i][j];
        }
        return res;
}

