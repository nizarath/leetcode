/* ----- find all numbers disappeared in array -- just freqs -- */  
int *findDisappearedNumbers(int *nums, int n, int *ret_size) 
{
        int *freq = calloc(n, sizeof(int));
        for (int i = 0; i < n; i++)
                freq[nums[i] - 1]++;
        int *res = malloc(n * sizeof(int));
        int top = 0;
        for (int i = 0; i < n; i++)
                if (freq[i] == 0)
                        res[top++] = i + 1;
        *ret_size = top;
        free(freq);
        return res;
}

