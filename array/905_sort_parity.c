int *sortArrayByParity(int *nums, int n, int *nret)
{       
        int *arr = malloc(n * sizeof(int));
        memcpy(arr, nums, n * sizeof(int));
        for (int i = 0; i < n - 1; i++)
                for (int j = i + 1; j < n; j++)
                        if (arr[j] % 2 == 0 && arr[i] % 2) {
                                int tmp = arr[j];
                                arr[j] = arr[i];
                                arr[i] = tmp;
                        }
        *nret = n;
        return arr;
}

