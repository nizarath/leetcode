static int cmp(const void *a, const void *b)
{
        int x = *(const int *)a;
        int y = *(const int *)b;
        return (x > y) - (x < y);
}

int *findOriginalArray(int *changed, int n, int *n_ret)
{
        if (n % 2) {
                *n_ret = 0;
                return NULL;
        }
        qsort(changed, n, sizeof(int), cmp);
        int *res = malloc(n / 2 * sizeof(int));
        int top = 0;

        for (int l = 0, r = 1; l < n; l++) {
                if (changed[l] == -1)
                        continue;
                if (r <= l)
                        r = l + 1;
                int target = 2 * changed[l];
                while (r < n && changed[r] < target)
                        r++;
                if (r == n || changed[r] != target) {
                        free(res);
                        *n_ret = 0;
                        return NULL;
                }
                res[top++] = changed[l];
                changed[r] = -1;
                r++;
        }

        *n_ret = top;
        return res;
}

