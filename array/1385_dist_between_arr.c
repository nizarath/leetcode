static int icmp(const void *a, const void *b)
{
        int x = *(int *)a;
        int y = *(int *)b;
        return (x > y) - (x < y);
}

/* arr is sorted */
static int find_closest(int *nums, int n, int target)
{
        int l = 0, r = n - 1;
        while (l <= r) {
                int m = l + (r - l) / 2;
                if (nums[m] == target)
                        return nums[m];
                if (nums[m] > target)
                        r = m - 1;
                else
                        l = m + 1;
        }
        /* boundary check if value is less than all or more than all */
        if (l == 0)
                return nums[0];
        if (l == n)
                return nums[n - 1];
        /* choose between r (== l - 1) and l */
        if (target - nums[r] <= nums[l] - target)
                return nums[r];
        return nums[l];
}

/* O(N1logN2) solution -- each arr1 element is compared to closest in 
 *                        arr2
 */
int findTheDistanceValue(int *arr1, int n1, int *arr2, int n2, int d)
{
        qsort(arr2, n2, sizeof(int), icmp);
        int nfar = 0;
        for (int i = 0; i < n1; i++) {
                int val = find_closest(arr2, n2, arr1[i]);
                if (abs(arr1[i] - val) > d)
                        nfar++;
        }
        return nfar;
}

