static int do_row2(int **M, int *res, int top, int row, int startcol, int len, int dir)
{
        if (dir)
                for (int i = startcol; i < startcol + len; i++)
                        M[row][i] = res[top++];
        else
                for (int i = startcol; i > startcol - len; i--)
                        M[row][i] = res[top++];
        return top;
}

static int do_col2(int **M, int *res, int top, int startrow, int col, int len, int dir)
{
        if (dir)
                for (int i = startrow; i < startrow + len; i++)
                        M[i][col] = res[top++];
        else
                for (int i = startrow; i > startrow - len; i--)
                        M[i][col] = res[top++];
        return top;
}

int **generateMatrix(int n, int *ret_size, int **ret_col_size)
{
        /* alloc mem */
        *ret_size = n;
        *ret_col_size = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++)
                (*ret_col_size)[i] = n;
        int **M = malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++)
                M[i] = malloc(n * sizeof(int));
        /* input array */
        int N = n * n;
        int *arr = malloc(N * sizeof(int));
        for (int i = 0; i < N; i++)
                arr[i] = i+1;
        /* walking through mat */
        int m = n, startx = 0, starty = 0;
        for (int top = 0; ; startx++, starty++, m-=2, n-=2) {
                top = do_row2(M, arr, top, startx, starty, n, 1);
                if (top == N)
                        break;
                top = do_col2(M, arr, top, startx + 1, starty + n - 1, m - 1, 1);
                if (top == N)
                        break;
                top = do_row2(M, arr, top, startx + m - 1, starty + n - 2, n - 1, 0);
                if (top == N)
                        break;
                top = do_col2(M, arr, top, startx + m - 2, starty, m - 2, 0);
                if (top == N)
                        break;
        }
        free(arr);
        return M;
}

