/* ------------------------------------------------------- */

typedef struct {
        int **sums;
        int m, n;
} NumMatrix;

NumMatrix *numMatrixCreate(int **nums, int m, int *n_col)
{
        int n = *n_col;
        /* alloc */
        NumMatrix *mat = malloc(sizeof(*mat));
        mat->sums = malloc((m + 1) * sizeof(int *));
        for (int i = 0; i < m + 1; i++)
                mat->sums[i] = malloc((n + 1) * sizeof(int));
        /* padding as sums[0] = 0 in 1D */
        memset(mat->sums[0], 0, (n + 1) * sizeof(int));
        for (int i = 0; i < m + 1; i++)
                mat->sums[i][0] = 0;
        /* precached sums */
        for (int i = 1; i <= m; i++)
                for (int j = 1; j <= n; j++)
                        mat->sums[i][j] = nums[i-1][j-1] +
                                mat->sums[i-1][j] + mat->sums[i][j-1] -
                                mat->sums[i-1][j-1];
        mat->m = m;
        mat->n = n;
        return mat;
}

int numMatrixSumRegion(NumMatrix *mat, int r1, int c1, int r2, int c2)
{
        return mat->sums[r2 + 1][c2 + 1] - mat->sums[r2 + 1][c1] -
                mat->sums[r1][c2 + 1] + mat->sums[r1][c1];
}

void numMatrixFree(NumMatrix *mat)
{
        for (int i = 0; i < mat->m + 1; i++)
                free(mat->sums[i]);
        free(mat->sums);
        free(mat);
}

