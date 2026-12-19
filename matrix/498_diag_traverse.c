/*
 * each diagonal has same d = r + c, d = 0 to m + n - 2
 * up-right diagonals are even, down-left are odd
 *
 * starting points:
 * - d even (r--, c++): r = (d < m) ? d : m - 1, c = d - r
 * - d off (r++, c--): c = (d < n) ? d : n - 1, r = d - c
 */
int *findDiagonalOrder(int **M, int m, int *n_size, int *ret_size)
{
        int n = *n_size;
        *ret_size = m * n;
        int *res = malloc(m * n * sizeof(int));
        int top = 0, r, c;
        for (int d = 0; d < m + n - 1; d++)
                if (d % 2 == 0) {
                        /* upright: r--, c++ */
                        r = (d < m) ? d : m - 1;
                        c = d - r;
                        while (r >= 0 && c < n)
                                res[top++] = M[r--][c++];
                } else {
                        /* downleft: r++, c-- */
                        c = (d < n) ? d : n - 1;
                        r = d - c;
                        while (r < m && c >= 0)
                                res[top++] = M[r++][c--];
                }
        return res;
}

