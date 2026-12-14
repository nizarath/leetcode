/*
 * the only non-trivial part is to avoid duplicates during recursion (rather
 * than generate all and then remove them) -- by skipping consecutive dups
 * in do_permute loop after input array is sorted in caller.
 * Also the result array has <= n! rows.
 *
 * (worst case -- one long array of same values, will otherwise require O(n!)
 * generation)
 */

/* removes element of idx from arr[n] */
static void shrink(int *arr, int n, int idx)
{
        for (int i = idx; i < n-1; i++)
                arr[i] = arr[i+1];
}

static void do_permute(int *nums, int n, int *cur_perm, int depth, int **res, int *row)
{
        if (n == 0) {
                res[*row] = malloc(depth * sizeof(int));
                memcpy(res[(*row)++], cur_perm, depth * sizeof(int));
                return;
        }
        int arr[n];
        for (int i = 0; i < n; i++) {
                if (i > 0 && nums[i] == nums[i - 1])
                        continue;
                memcpy(arr, nums, n*sizeof(int));
                /* all permutations starting with nums[i] */
                shrink(arr, n, i);
                cur_perm[depth] = nums[i];
                do_permute(arr, n-1, cur_perm, depth+1, res, row);
        }
}

static int icmp(const void *ap, const void *bp)
{
        int a = *(int *)ap;
        int b = *(int *)bp;
        return (a > b) - (a < b);
}

int **permuteUnique(int *nums, int n, int *nret, int **nret_cols)
{
        /* set mem for output - 1 */
        int len = 1;
        for (int i = 1; i <= n; i++)
                len *= i;
        int **res = malloc(len * sizeof(int *));

        /* logic */
        int cur_perm[n];
        int row = 0;
        qsort(nums, n, sizeof(int), icmp);
        do_permute(nums, n, cur_perm, 0, res, &row);

        /* mem for output 2 - different from unique version */
        *nret = row;
        *nret_cols = malloc(row * sizeof(int));
        for (int i = 0; i < row; i++)
                (*nret_cols)[i] = n;
        return res;
}
