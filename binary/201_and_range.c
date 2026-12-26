/* this clears rightmost 1 bits in loop, until match with common
prefix in left (which is smaller than right) happens
*/
int rangeBitwiseAnd(int left, int right)
{
        while (left < right)
                right &= (right - 1);
        return right;
}
