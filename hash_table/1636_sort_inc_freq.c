int *frequencySort(int *nums, int n, int *n_ret)
{
        int *res = malloc(n * sizeof(int));
        memcpy(res, nums, n * sizeof(int));
        *n_ret = n;
        int freq[201] = { 0 };
        for (int i = 0; i < n; i++)
                freq[res[i] + 100]++;
        for (int i = 0; i < n-1; i++)
                for (int j = i+1; j < n; j++) {
                        int f2 = freq[res[j] + 100];
                        int f1 = freq[res[i] + 100];
                        if (f2 < f1 || (f2 == f1 && res[j] > res[i])) {
                                int tmp = res[i];
                                res[i] = res[j];
                                res[j] = tmp;
                        }       
                }       
        return res;
}

