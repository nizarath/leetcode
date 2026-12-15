static int cmp(const void *a, const void *b)
{
        int x = *(const int *)a;
        int y = *(const int *)b;
        return (x > y) - (x < y);
}

/* finds all unique pairs in sorted nums[0..n-1] summing to target */
static void twoSum(int *nums, int n, int first, int target,
                   int ***res, int *count, int *cap)
{
        for (int l = 0, r = n - 1; l < r; ) {
                int sum = nums[l] + nums[r];
                if (sum == target) {
                        if (*count == *cap) {
                                *cap *= 2;
                                *res = realloc(*res, *cap * sizeof(int *));
                        }
                        (*res)[*count] = malloc(3 * sizeof(int));
                        (*res)[*count][0] = first;
                        (*res)[*count][1] = nums[l];
                        (*res)[*count][2] = nums[r];
                        (*count)++;

                        while (l < r && nums[l] == nums[l + 1]) 
                                l++;
                        while (l < r && nums[r] == nums[r - 1]) 
                                r--;
                        l++;
                        r--;
                } else if (sum < target) {
                        l++;
                } else {
                        r--;
                }
        }
}

int **threeSum(int *nums, int n, int *ret_size, int **ret_cols)
{
        qsort(nums, n, sizeof(int), cmp);

        int cap = 16;
        int count = 0;
        int **res = malloc(cap * sizeof(int *));

        for (int i = 0; i < n - 2; i++) {
                if (nums[i] > 0)
                        break;
                if (i > 0 && nums[i] == nums[i - 1])
                        continue;
                twoSum(nums + i + 1, n - 1 - i, nums[i], -nums[i],
                       &res, &count, &cap);
        }

        *ret_size = count;
        *ret_cols = malloc(count * sizeof(int));
        for (int i = 0; i < count; i++)
                (*ret_cols)[i] = 3;
        return res;
}

