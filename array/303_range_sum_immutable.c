/* --------------------- range sum query -- immutable ----------------- */
/* precaches sums */
typedef struct {
        int *sums;      /* sums of i first elements */
} NumArray;

NumArray *numArrayCreate(int *nums, int n)
{
        NumArray *narr = malloc(sizeof(*narr));
        narr->sums = malloc((n + 1) * sizeof(int));
        narr->sums[0] = 0;
        for (int i = 1; i <= n; i++)
                narr->sums[i] = narr->sums[i-1] + nums[i-1];
        return narr;
}

int numArraySumRange(NumArray *narr, int l, int r)
{       
        return narr->sums[r+1] - narr->sums[l];
}

void numArrayFree(NumArray *narr)
{
        free(narr->sums);
        free(narr);
}

