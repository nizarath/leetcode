/* ------------------------- spiral matrix <---> 1D ---------------- */
static int do_row(int **M, int *res, int top, int row, int startcol, int len, int dir)
{
        if (dir)
                for (int i = startcol; i < startcol + len; i++)
                        res[top++] = M[row][i];
        else
                for (int i = startcol; i > startcol - len; i--)
                        res[top++] = M[row][i];
        return top;
}

static int do_col(int **M, int *res, int top, int startrow, int col, int len, int dir)
{
        if (dir)
                for (int i = startrow; i < startrow + len; i++)
                        res[top++] = M[i][col];
        else
                for (int i = startrow; i > startrow - len; i--)
                        res[top++] = M[i][col];
        return top;
}

int *spiralOrder(int **M, int m, int *n_arr, int *ret_size)
{
        int n = n_arr[0];
        *ret_size = m*n;
        int *res = malloc(m*n*sizeof(int));
        int startx = 0, starty = 0;
        for (int top = 0; ; startx++, starty++, m -= 2, n -= 2) {
                top = do_row(M, res, top, startx, starty, n, 1);
                if (top == *ret_size)
                        break;
                top = do_col(M, res, top, startx + 1, starty + n - 1, m - 1, 1);
                if (top == *ret_size)
                        break;
                top = do_row(M, res, top, startx + m - 1, starty + n - 2, n - 1, 0);
                if (top == *ret_size)
                        break;
                top = do_col(M, res, top, startx + m - 2, starty, m - 2, 0);
                if (top == *ret_size)
                        break;
        }
        return res;
}

