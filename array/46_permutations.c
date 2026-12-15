/* ------------------------- permut -------------------- */

/* removes element of idx from arr[n] */
static void shrink(int *arr, int n, int idx)
{
        for (int i = idx; i < n-1; i++)
                arr[i] = arr[i+1];
}

static void do_permute(int *nums, int n, int *cur_perm, int depth, int **res, int *row)
{
        if (n == 0) {
                memcpy(res[(*row)++], cur_perm, depth * sizeof(int));
                return;
        }
        int arr[n];
        for (int i = 0; i < n; i++) {
                memcpy(arr, nums, n*sizeof(int));
                /* all permutations starting with nums[i] */
                shrink(arr, n, i);
                cur_perm[depth] = nums[i];
                do_permute(arr, n-1, cur_perm, depth+1, res, row);
        }
}

int **permute(int *nums, int n, int *nret, int **nret_cols)
{
        /* set mem for output */
        int len = 1;
        for (int i = 1; i <= n; i++)
                len *= i;
        int **res = malloc(len * sizeof(int *));
        for (int i = 0; i < len; i++)
                res[i] = malloc(n * sizeof(int));
        *nret = len;
        *nret_cols = malloc(len * sizeof(int));
        for (int i = 0; i < len; i++)
                (*nret_cols)[i] = n;
        /* logic */
        int cur_perm[n];
        int row = 0;
        do_permute(nums, n, cur_perm, 0, res, &row);
        return res;
}

