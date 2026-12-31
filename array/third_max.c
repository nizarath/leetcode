/* alternative to 3 ints + 3 bool markers is long long including 
 * values beyond int range as markers
 *
 * the non-trivial issue is shifting of previous maxima down
 */
int thirdMax(int *nums, int n)
{
        /* to avoid undefined only: */
        int max1 = 0, max2 = 0, max3 = 0;
        bool set1 = false, set2 = false, set3 = false;
        for (int i = 0; i < n; i++) {
                int val = nums[i];
                if (!set1 || val > max1) {
			/* 2 "falls" to 3, even if trash, set 
			 * checks */
                        max3 = max2;
                        set3 = set2;
                        max2 = max1;
                        set2 = set1;
                        max1 = val;
                        set1 = true;
                } else if (val != max1 && (!set2 || val > max2)) {
			/* same */
                        max3 = max2;
                        set3 = set2;
                        max2 = val;
                        set2 = true;
                } else if (val != max1 && val != max2 &&
                                (!set3 || val > max3)) {
                        max3 = val;
                        set3 = true;
                }
        }
	/* the task requirement */
        return set3 ? max3 : max1;
}
