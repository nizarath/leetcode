bool lsearch(int *nums, int n, int target)
{
        for (int l = 0, r = n-1; l <= r; ) {
                int m = (l + r)/2;
                if (nums[m] == target)
                        return true;
                if (nums[m] > target)
                        r = m - 1;
                else
                        l = m + 1;
        }       
        return false;
}       

bool searchMatrix(int **M, int m, int *n_size, int target)
{       
        int n = *n_size; 
        for (int up = 0, bottom = m-1; up <= bottom; ) {
                int mid = (up+bottom)/2;
                if (target >= M[mid][0] && target <= M[mid][n-1])
                        return lsearch(M[mid], n, target);
                else if (target < M[mid][0]) 
                        bottom = mid - 1;
                else
                        up = mid + 1;
        }
        return false;
}

