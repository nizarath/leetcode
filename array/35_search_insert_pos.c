int searchInsert(int *nums, int n, int target)
{       
        int l, r;
        for (l = 0, r = n-1; l <= r; ) { 
                int m = (l + r)/2;
                if (nums[m] == target)
                        return m;
                if (nums[m] > target)
                        r = m - 1;
                else    
                        l = m + 1;
        }
        return l;
}

