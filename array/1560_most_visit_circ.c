/* ----------------------- most visited in circular track ------------------ */
/*
 *
 * there are 2 issues in accumulating frequencies:
 * - wrapping from higher to lower sectors in same pass
 * - not counting beg/end sector twice on neighboring iterations
 *
 * rounds has >=2 elements
 */
int *mostVisited(int n, int *rounds, int nrounds, int *nret)
{
        int *res = malloc(n * sizeof(int));
        int *freq = calloc(n, sizeof(int));
        int beg_idx = rounds[0] - 1, end_idx;
        for (int i = 1; i < nrounds; i++) {
                end_idx = rounds[i] - 1;
                for (int j = beg_idx; j != end_idx; j = (j + 1) % n)
                        freq[j]++;
                beg_idx = end_idx;
        }
        freq[end_idx]++;
        int max = 0;
        for (int i = 0; i < n; i++)
                if (freq[i] > max)
                        max = freq[i];
        int top = 0;
        for (int i = 0; i < n; i++)
                if (freq[i] == max)
                        res[top++] = i+1;
        *nret = top;
        return res;
}

