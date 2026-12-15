int **transpose(int **M, int m, int *n_col, int *m_ret, int **n_col_ret)
{
        /* alloc result */
        int m2 = *n_col;
        int n2 = m;
        *m_ret = m2;
        *n_col_ret = malloc(m2 * sizeof(int));
        for (int i = 0; i < m2; i++)
                (*n_col_ret)[i] = n2;
        int **res = malloc(m2 * sizeof(int *));
        for (int i = 0; i < m2; i++)
                res[i] = malloc(n2 * sizeof(int));
        /* logic */
        for (int i = 0; i < m2; i++)
                for (int j = 0; j < n2; j++)
                        res[i][j] = M[j][i];
        return res;
}

