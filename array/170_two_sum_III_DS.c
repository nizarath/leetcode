static int icmp(const void *ap, const void *bp)
{
        int a = *(int *)ap;
        int b = *(int *)bp;
        return (a > b) - (a < b);
}

typedef struct {
        int arr[10000];
        int top;
        bool is_sorted;
} TwoSum;

TwoSum *twoSumCreate(void)
{
        TwoSum *ds = malloc(sizeof(*ds));
        ds->top = 0;
        ds->is_sorted = true;
        return ds;
}

void twoSumAdd(TwoSum *ds, int num)
{
        ds->arr[ds->top++] = num;
        ds->is_sorted = false;
}

bool twoSumFind(TwoSum *ds, int target)
{
        if (ds->top <= 1)
                return false;
        if (!ds->is_sorted) {
                qsort(ds->arr, ds->top, sizeof(int), icmp);
                ds->is_sorted = true;
        }
        for (int l = 0, r = ds->top - 1; l < r; ) {
                long long sum = (long long)ds->arr[l] + ds->arr[r];
                if (sum == target)
                        return true;
                if (sum < target)
                        l++;
                else
                        r--;
        }
        return false;
}

void twoSumFree(TwoSum *ds)
{
        free(ds);
}

