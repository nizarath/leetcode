void rotate(int *nums, int n, int k)
{
        int nrot = k % n;
        if (nrot == 0)
                return;
        int *arr = malloc(nrot * sizeof(int));
        memcpy(arr, nums + n - nrot, nrot*sizeof(int));
        memmove(nums + nrot, nums, (n - nrot)*sizeof(int));
        memcpy(nums, arr, nrot*sizeof(int));
        free(arr);
}

