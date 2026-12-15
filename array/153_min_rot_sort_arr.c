/* rotated sorted array */
/* binary search to find place where order breaks */
int findMin(int *nums, int n)
{
        int l = 0, r = n - 1;
        while (l < r) {
                int mid = l + (r - l) / 2;
                if (nums[mid] > nums[r])
                        l = mid + 1;
                else
                        r = mid;
        }
        return nums[l];
}
