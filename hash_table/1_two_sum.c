/*
 * return array of indices whose elements add up to target 
 * (exists exactly one solution by constraints).
 * O(N^2) is trivial, this is O(N log N)
 */
struct pair {
        int val;
        int idx;
};

static int cmp(const void *a, const void *b)
{
        int x = ((struct pair *)a)->val;
        int y = ((struct pair *)b)->val;
        return (x > y) - (x < y);
}

int *twoSum(int *nums, int n, int target, int *nret)
{
        struct pair *arr = malloc(n * sizeof(struct pair));
        for (int i = 0; i < n; i++) { 
                arr[i].val = nums[i];
                arr[i].idx = i;
        }
        qsort(arr, n, sizeof(struct pair), cmp);
        int *res = malloc(2 * sizeof(int));
        *nret = 2; 
        for (int l = 0, r = n-1; l < r; ) {
                int sum = arr[l].val + arr[r].val;
                if (sum == target) { 
                        res[0] = arr[l].idx;
                        res[1] = arr[r].idx;
                        free(arr);
                        return res;
                }
                if (sum < target)
                        l++;
                else
                        r--;
        }
        free(arr);
        *nret = 0;
        return NULL;
}
/* --------------------------------------------------------------------------------------- */

