/* rotation 90 deg clockwise -- rotating rings with decreasing their size
 * and there are n / 2 in total (for odd case center does not move)
 */
void rotate(int **M, int n, int *stuff)
{
        for (int k = 0; k < n/2; k++) {
                int end = n - 1 - k;    /* bottom-right index */
                /* moving along elements in one edge */
                for (int i = 0; i < end - k; i++) {
                        int tmp = M[k][k+i];    /* top */
                        M[k][k+i] = M[end-i][k];        /* left -> top */
                        M[end-i][k] = M[end][end-i];    /* bottom -> left */
                        M[end][end-i] = M[k+i][end];    /* right -> bottom */
                        M[k+i][end] = tmp;              /* top -> right */
                }
        }
}

