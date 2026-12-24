/* based on balance trick, balance [-n;n] has 2n values,
 * -1 means not yet seen, when the balance appears again,
 *  it means subarray with equal number of 1 and 0 was crossed */
int findMaxLength(int *nums, int n)
{
        int *first_seen = malloc((2 * n + 1) * sizeof(int));
        memset(first_seen, -1, (2 * n + 1) * sizeof(int));

        int balance = 0, max_len = 0;
        for (int i = 0; i < n; i++) {
                balance += nums[i] ? 1 : -1;
                if (balance == 0) {
                        max_len = i + 1;
                } else if (first_seen[balance + n] != -1) {
                        int len = i - first_seen[balance + n];
                        if (len > max_len)
                                max_len = len;
                } else {
                        first_seen[balance + n] = i;
                }
        }
        free(first_seen);
        return max_len;
}

