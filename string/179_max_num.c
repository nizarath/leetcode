static int cmp(const void *p1, const void *p2)
{
        const char *a = *(char **)p1;
        const char *b = *(char **)p2;
        char ab[24], ba[24];
        sprintf(ab, "%s%s", a, b);
        sprintf(ba, "%s%s", b, a);
        return strcmp(ba, ab);
}

char *largestNumber(int *nums, int n)
{
        char **strs = malloc(n * sizeof(char *));
        int total_len = 1;
        for (int i = 0; i < n; i++) {
                strs[i] = malloc(12);
                total_len += sprintf(strs[i], "%d", nums[i]);
        }
        qsort(strs, n, sizeof(char *), cmp);
        if (strs[0][0] == '0') {        /* drop 0000... to 0 */
                for (int i = 0; i < n; i++)
                        free(strs[i]);
                free(strs);
                char *zero = strdup("0");
                return zero;
        }
        char *res = malloc(total_len);
        char *p = res;
        for (int i = 0; i < n; i++) {
                p += sprintf(p, "%s", strs[i]);
                free(strs[i]);
        }
        free(strs);
        return res;
}

