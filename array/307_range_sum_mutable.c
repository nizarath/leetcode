/* 
 * for mutable array approach ^ is bad, looping in O(n) to update all sums
 * Fenwick tree -- O(n) mem, O(logN) sum (query) or el (update);
 * it must store nums separately to calculate diffs
 *
 * "bit-indexed tree"
 */
typedef struct {
        int *bit;
        int *nums;
        int n;
} NumArray;

static void add_delta(NumArray *narr, int idx, int delta)
{
        for (int i = idx + 1; i <= narr->n; i += i & -i)
                narr->bit[i] += delta;
}

static int prefix_sum(NumArray *narr, int len)
{
        int sum = 0;
        for (int i = len; i > 0; i -= i & -i)
                sum += narr->bit[i];
        return sum;
}

NumArray *numArrayCreate(int *nums, int n)
{
        NumArray *narr = malloc(sizeof(*narr));
        narr->n = n;
        narr->nums = malloc(n * sizeof(int));
        narr->bit = calloc(n + 1, sizeof(int));
        for (int i = 0; i < n; i++) {
                narr->nums[i] = nums[i];
                add_delta(narr, i, nums[i]);
        }
        return narr;
}

void numArrayUpdate(NumArray *narr, int idx, int val)
{
        int delta = val - narr->nums[idx];
        narr->nums[idx] = val;
        add_delta(narr, idx, delta);
}

int numArraySumRange(NumArray *narr, int l, int r)
{
        return prefix_sum(narr, r + 1) - prefix_sum(narr, l);
}

void numArrayFree(NumArray *narr)
{
        if (!narr)
                return;
        free(narr->bit);
        free(narr->nums);
        free(narr);
}

