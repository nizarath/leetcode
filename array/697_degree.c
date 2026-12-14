int findShortestSubArray(int *arr, int n)
{       
        int freq[50000] = { 0 };
        int first[50000];
        memset(first, -1, sizeof(first));
        int deg = 0, min_deg_len = INT_MAX;
        for (int i = 0; i < n; i++) {
                int val = arr[i];
                freq[val]++;
                if (first[val] == -1)
                        first[val] = i;
                int deg_len = i - first[val] + 1;
                if (deg < freq[val]) {
                        deg = freq[val];
                        /* tie deg and deg_len */
                        min_deg_len = i - first[val] + 1;       
                } else if (deg == freq[val] && min_deg_len > deg_len)
                        min_deg_len = deg_len;
        }
        return min_deg_len;
}

