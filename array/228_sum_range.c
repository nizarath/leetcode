/* --------- minimum list of covering ranges ------- */
char **summaryRanges(int *nums, int n, int *ret_size)
{
        char **ranges = malloc(n * sizeof(char *));
        int top = 0, opened = 0, start;
        for (int i = 0; i < n; i++)
                if (!opened) {
                        ranges[top] = malloc(30); /* if -2147483648->2147483647 */
                        start = nums[i];
                        sprintf(ranges[top], "%d", start);
                        opened = 1;
                } else if (nums[i] != nums[i-1] + 1LL) {
                        if (start != nums[i-1]) {
                                char append[30];
                                sprintf(append, "->%d", nums[i-1]);
                                strcat(ranges[top], append);
                        }
                        top++;
                        opened = 0;
                        i--;    /* do not skip this value */
                }
        if (opened) {
                if (start != nums[n - 1]) {
                        char append[30];
                        sprintf(append, "->%d", nums[n-1]);
                        strcat(ranges[top], append);
                }
                top++;
        }
        *ret_size = top;
        return ranges;
}

