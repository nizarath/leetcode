/* values are 1..n-1 */
/* the simplest solution is get expected (n-1)n/2 sum and subtract from
 * actual -- but it works only for unique duplicate, not for many
 *
 * instead, simulate with loop detection algorith treating values as 
 * next indexes (i.e. there is one loop, one repeated value)
 */
int findDuplicate(int *nums, int n)
{
        int slow = nums[0];
        int fast = nums[0];
        do {
                slow = nums[slow];
                fast = nums[nums[fast]];
        } while (slow != fast);
        slow = nums[0];
        while (slow != fast) {
                slow = nums[slow];
                fast = nums[fast];
        }
        return slow;
}

