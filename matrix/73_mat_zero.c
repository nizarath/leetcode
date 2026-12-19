/* direct in-place approach will clear out innocent rows/cols,
 * and storing indexes of 0 elements is not O(1) memory
 *
 * instead, when we find zero element, its row/col must be wiped away
 * anyway, so we store 0 as marker for that in M[i][0] and M[0][j]
 *
 * in second path for each M[i][j] (except i=0, j=0 to avoid wiping col/row 0
 * themselves, that is handled after) wiping happens
 *
 * however, M[0][0] is ambiguous -- whether wipe row 0/col 0/both, 
 * hence it is considered as "wipe row 0" and "wipe col 0" is stored as
 * 1 extra byte (still O(1))
 */
void setZeroes(int **M, int m, int *n_size)
{
        int n = *n_size;
        bool first_col_zero = false;
        for (int i = 0; i < m; i++) {
                if (M[i][0] == 0)
                        first_col_zero = true;
                for (int j = 1; j < n; j++)
                        if (M[i][j] == 0) {
                                M[i][0] = 0;
                                M[0][j] = 0;
                        }
        }
        for (int i = 1; i < m; i++)
                for (int j = 1; j < n; j++)
                        if (M[i][0] == 0 || M[0][j] == 0)
                                M[i][j] = 0;
        if (M[0][0] == 0)
                for (int i = 0; i < n; i++)
                        M[0][i] = 0;
        if (first_col_zero)
                for (int i = 0; i < m; i++)
                        M[i][0] = 0;
}

