static int cmp(const void *a, const void *b)
{
        int x = *(const int *)a;
        int y = *(const int *)b;
        return (x > y) - (x < y);
}

int threeSumClosest(int *nums, int n, int target)
{
        qsort(nums, n, sizeof(int), cmp);
        int closest = nums[0] + nums[1] + nums[2];
        for (int i = 0; i < n - 2; i++) {
                if (i > 0 && nums[i] == nums[i-1])
                        continue;
                for (int l = i + 1, r = n - 1; l < r; ) {
                        int sum = nums[i] + nums[l] + nums[r];
                        if (sum == target)
                                return target;
                        if (abs(sum - target) < abs(closest - target))
                                closest = sum;
                        if (sum < target)
                                l++;
                        else
                                r--;
                }
        }
        return closest;
}


