/* in-place reverse of words:
 * reverse whole string and then just inside words,
 * using same reversal below
 */
/* for non-0-ed strings */
static void str_rev(char *s, int len)
{
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

void reverseWords(char *s, int n)
{
        str_rev(s, n);
        bool in_word = false;
        int wstart = 0;
        for (int i = 0; i <= n; i++) {
                char c = (i < n) ? s[i] : ' ';
                if (!in_word && c != ' ') {
                        in_word = true;
                        wstart = i;
                } else if (in_word && c == ' ') {
                        in_word = false;
                        str_rev(s + wstart, i - wstart);
                }
        }
}

