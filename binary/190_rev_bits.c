/* constraints are n >= 0, or cast to unsigned;
 * for the follow-up question "if called many times", caching 
 * of 256 byte inverses is sufficient
 */
int reverseBits(int n)
{       
        int res = 0;
        for (int pos = 31; n > 0; pos--, n >>= 1) {
                int bit = n & 1;
                res |= (bit << pos);
        }       
        return res;
}
