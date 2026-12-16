/* merged array is in nums1 (m + n size), nums2 is n size,
 * extra two arguments are due to idiotic leetcode generator */
void merge(int *nums1, int n1size, int m, int *nums2, int n2size, int n)
{
        /* avoid overwriting nums1 in case first merged are from nums2 */
        memmove(nums1 + n, nums1, m*sizeof(int));
        int top = 0;
        for (int i = n, j = 0; top < m + n; ) 
                /* check if nums2 ran out first */
                if (j == n || (i < m + n && nums1[i] <= nums2[j]))
                        nums1[top++] = nums1[i++];
                else    
                        nums1[top++] = nums2[j++];
}       

