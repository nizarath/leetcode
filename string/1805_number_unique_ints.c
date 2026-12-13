static int scmp(const void *sa, const void *sb)
{
        char *a = *(char **)sa;
        char *b = *(char **)sb;
        return strcmp(a, b);
}

/* not int *nums + atoi because leetcode allows full string of digits */
int numDifferentIntegers(char *s)
{
        char buf[1001];
        int nstart; 
        char **nums = malloc(1000 * sizeof(char *));
        int n = 0; 
        for (int i = 0; s[i]; i++) {
                if (!isdigit(s[i])) {
                        s[i] = ' ';
                        continue;
                }
                nstart = i;
                while (isdigit(s[i]))
                        i++;
                memcpy(buf, s + nstart, i - nstart);
                buf[i - nstart] = 0;
                int j; 
                for (j = 0; buf[j] == '0' && buf[j + 1]; j++)
                        ; 
                nums[n++] = strdup(buf + j);
                if (!s[i])
                        break;
        }
        qsort(nums, n, sizeof(char *), scmp);
        int nuniq = 0;
        for (int i = 0; i < n; ) {
                nuniq++; 
                int j;
                for (j = i + 1; j < n && !strcmp(nums[j], nums[i]); j++)
                        ;
                i = j;
        }
        for (int i = 0; i < n; i++)
                free(nums[i]);
        free(nums);
        return nuniq;
}
