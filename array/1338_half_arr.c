static int rev_cmp(const void *ap, const void *bp)
{
        int a = *(int *)ap;
        int b = *(int *)bp;
        return (b > a) - (b < a);
}

#define MAXVAL          100000

int minSetSize(int *arr, int n)
{
        int *freq = calloc(MAXVAL, sizeof(int));
        for (int i = 0; i < n; i++)
                freq[arr[i]-1]++;
        qsort(freq, MAXVAL, sizeof(int), rev_cmp);
        int top = 0;
        int nrm = 0;
        for (int rm = 0; rm < n/2; top++) {
                rm += freq[top];
                nrm++;
        }
        free(freq);
        return nrm;
}

