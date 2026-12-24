int sumOfUnique(int *nums, int n)
{
        int *freq = calloc(100, sizeof(int));
        for (int i = 0; i < n; i++)
            freq[nums[i] - 1]++;
        int sum = 0;
        for (int i = 0; i < 100; i++)
            if (freq[i] == 1)
                sum += i + 1;
        free(freq);
        return sum;
}
