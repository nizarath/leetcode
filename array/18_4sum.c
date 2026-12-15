static int cmp(const void *a, const void *b)
{
        int x = *(const int *)a;
        int y = *(const int *)b;
        return (x > y) - (x < y);
}

/* finds all unique pairs in sorted nums[0..n-1] summing to target */
static void twoSum(int *nums, int n, int a, int b, long long target,
                   int ***res, int *count, int *cap)
{
        for (int l = 0, r = n - 1; l < r; ) {
                long long sum = (long long)nums[l] + nums[r];
                if (sum == target) {
                        if (*count == *cap) {
                                *cap *= 2;
                                *res = realloc(*res, *cap * sizeof(int *));
                        }
                        (*res)[*count] = malloc(4 * sizeof(int));
                        (*res)[*count][0] = a;
                        (*res)[*count][1] = b;
                        (*res)[*count][2] = nums[l];
                        (*res)[*count][3] = nums[r];
                        (*count)++;

                        while (l < r && nums[l] == nums[l + 1]) l++;
                        while (l < r && nums[r] == nums[r - 1]) r--;
                        l++;
                        r--;
                } else if (sum < target) {
                        l++;
                } else {
                        r--;
                }
        }
}

/* 3Sum helper on sorted slice nums[0..n-1] */
static void threeSumHelper(int *nums, int n, int a, long long target,
                           int ***res, int *count, int *cap)
{
        for (int j = 0; j < n - 2; j++) {
                if (j > 0 && nums[j] == nums[j - 1])
                        continue;
                twoSum(nums + j + 1, n - 1 - j, a, nums[j],
                       target - nums[j], res, count, cap);
        }
}

int **fourSum(int *nums, int n, int target, int *ret_size, int **ret_cols)
{
        qsort(nums, n, sizeof(int), cmp);

        int cap = 16, count = 0;
        int **res = malloc(cap * sizeof(int *));

        for (int i = 0; i < n - 3; i++) {
                if (i > 0 && nums[i] == nums[i - 1])
                        continue;
                threeSumHelper(nums + i + 1, n - 1 - i, nums[i],
                               (long long)target - nums[i], &res, &count, &cap);
        }

        *ret_size = count;
        *ret_cols = malloc(count * sizeof(int));
        for (int i = 0; i < count; i++)
                (*ret_cols)[i] = 4;
        return res;
}

