/* n_doubled = 2 * n */
int *shuffle(int *nums, int n_doubled, int n, int *nret)
{       
        int *res = malloc(n_doubled * sizeof(int));
        *nret = n_doubled;
        for (int i1 = 0, i2 = 1; i1 < n_doubled; i1 += 2, i2 += 2) {
                res[i1] = nums[i1/2];
                res[i2] = nums[n + i2/2];
        }
        return res;
}

