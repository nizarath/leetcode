/* TODO: without frequency */

int repeatedNTimes(int *nums, int two_n)
{
        int freq[10001] = { 0 };
        for (int i = 0; i < two_n; i++)
                freq[nums[i]]++;
        for (int i = 0; i < 10001; i++)
                if (freq[i] > 1)
                        return i;
        return -1;
}

