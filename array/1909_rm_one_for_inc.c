static bool issorted(int *arr, int n)
{
        for (int i = 0; i < n - 1; i++) 
                if (arr[i] >= arr[i+1])
                        return false;
        return true;
}

bool canBeIncreasing(int *nums, int n)
{
        int arr[n - 1];
        for (int i = 0; i < n; i++) {
                int val = nums[i];
                memcpy(arr, nums, i * sizeof(int));
                memcpy(arr + i, nums + i + 1, (n - i - 1) * sizeof(int));
                if (issorted(arr, n - 1))
                        return true;
        }
        return false;
}

