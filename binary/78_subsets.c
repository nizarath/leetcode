int **subsets(int *arr, int n, int *ret_n, int **ret_col_ns)
{
        int mask = 0;
        *ret_n = 1 << n;
        int **ret = calloc(*ret_n, sizeof(int *));
        *ret_col_ns = malloc(*ret_n * sizeof(int));
        for (int i = 0; i < *ret_n; i++) {      /* all subsets */
                /* number of 1-bits is size of subset */
                int nones = 0;
                for (int val = i; val; val >>= 1)
                        nones += val & 1;
                (*ret_col_ns)[i] = nones;
                ret[i] = nones ? malloc(sizeof(int) * nones) : NULL;
                int next = 0;
                for (int j = 0; j < n; j++) {
                        int bit = (i >> j) & 1;
                        if (bit)
                                ret[i][next++] = arr[j];
                }       /* next should be nones */
        }
        return ret;
}

