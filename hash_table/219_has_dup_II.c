/* index info is lost in sorting values, so sort pairs (ind,val) based on val */
struct pair {
        int val;
        int idx;
};

static int cmp(const void *a, const void *b)
{
        const struct pair *pa = (struct pair *)a;
        const struct pair *pb = (struct pair *)b;
        if (pa->val != pb->val)
                return (pa->val > pb->val) - (pa->val < pb->val);
        return (pa->idx > pb->idx) - (pa->idx < pb->idx);
}

bool containsNearbyDuplicate(int *nums, int n, int k)
{
        struct pair *arr = malloc(n * sizeof(struct pair));
        for (int i = 0; i < n; i++) {
                arr[i].val = nums[i];
                arr[i].idx = i;
        }
        qsort(arr, n, sizeof(*arr), cmp);
        /* qsort is NOT guaranteed to be stable sort */
        for (int i = 1; i < n; i++)
                if (arr[i].val == arr[i-1].val &&
                                arr[i].idx - arr[i-1].idx <= k) {
                        free(arr);
                        return true;
                }
        free(arr);
        return false;
}

