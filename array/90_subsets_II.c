/* sorts array so that duplicates are near, 
 * for each duplicate-bit except the first: if 1 but previous was 0, 
 * skip calculation (the mask is invalid and the respective subset is not added)
 *
 * the rest is almost same as in usual subsets below
 *
 * ret_col_ns may contain unused values if there were duplicates 
 * and max_n > *ret_n, they will be in the end
 */

static int icmp(const void *p1, const void *p2)
{
        return *(int *)p1 - *(int *)p2;
}

int **subsetsWithDup(int *arr, int n, int *ret_n, int **ret_col_ns)
{
        qsort(arr, n, sizeof(int), icmp);
        int max_n = 1 << n;
        int **ret = calloc(max_n, sizeof(int *));
        *ret_col_ns = malloc(max_n * sizeof(int));

        int next_subset = 0;
        for (int i = 0; i < max_n; i++) {       /* all subsets */
                /* check if current subset should NOT be added (i.e. duplicate) */
                bool skip = false;
                for (int j = 1; j < n; j++)
                        if (arr[j] == arr[j-1] && (i >> j) & 1 &&
                                        (((i >> (j - 1)) & 1) == 0)) {
                                skip = true;
                                break;
                        }
                if (skip)
                        continue;

                /* number of 1-bits is size of subset */
                int nones = 0;
                for (int val = i; val; val >>= 1)
                        nones += val & 1;

                (*ret_col_ns)[next_subset] = nones;
                ret[next_subset] = nones ? malloc(sizeof(int) * nones) : NULL;

                int next_el = 0;
                for (int j = 0; j < n; j++) {
                        if ((i >> j) & 1)
                                ret[next_subset][next_el++] = arr[j];
                }       /* next should be nones */
                next_subset++;
        }
        *ret_n = next_subset;

        return ret;
}
