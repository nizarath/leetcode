/* 
 * 1) power of 2 test -- n & (n - 1) removes rightmost one bit (becoming 0 in
 *     power of 2 or zero)
 * 2) check that bit alone was in even position (& with 0b1010...1010 gives 0)
 */
bool isPowerOfFour(int n)
{
        return n > 0 && (n & (n - 1)) == 0 && (n & 0xaaaaaaaa) == 0;
}

