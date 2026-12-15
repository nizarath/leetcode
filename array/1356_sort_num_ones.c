static int bit_count(int val)
{
        int n;
        for (n = 0; val; val >>= 1)
                n += (val & 1);
        return n;
}

static int bit_cmp(int a, int b)
{
        int n1 = bit_count(a);
        int n2 = bit_count(b);
        if (n1 == n2)
                return (a > b) - (a < b);
        return (n1 > n2) - (n1 < n2);
}

int *sortByBits(int *arr, int n, int *n_ret)
{
        int *res = malloc(n * sizeof(int));
        memcpy(res, arr, n * sizeof(int));
        *n_ret = n;
        for (int i = 0; i < n-1; i++)
                for (int j = i+1; j < n; j++)
                        if (bit_cmp(res[j], res[i]) < 0) {
                                int tmp = res[i];
                                res[i] = res[j];
                                res[j] = tmp;
                        }
        return res;
}

