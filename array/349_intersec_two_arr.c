/*
 * TODO: constraints here are ni <= 1000, so O(N^2) is fine, what if no? 
 *
 * I assume input arrays can be sorted.
 */
int icmp(const void *a, const void *b)
{
        int x = *(int *)a;
        int y = *(int *)b;
        return (x > y) - (x < y);
}

/* output must be unique */
int *intersection(int *nums1, int n1, int *nums2, int n2, int *ret_size)
{
        qsort(nums1, n1, sizeof(int), icmp);
        qsort(nums2, n2, sizeof(int), icmp);
        int *res = malloc((n1 + n2) * sizeof(int));
        int top = 0;
        for (int i = 0, j = 0; i < n1 && j < n2; ) {
                if (nums1[i] == nums2[j]) {
                        /* top == 0 to allow first element writing */
                        if (top == 0 || (top && nums1[i] != res[top - 1]))
                                res[top++] = nums1[i];
                        i++;
                        j++;
                } else if (nums1[i] < nums2[j]) {
                        i++;
                } else {
                        j++;
                }
        }
        *ret_size = top;
        return res;
}

