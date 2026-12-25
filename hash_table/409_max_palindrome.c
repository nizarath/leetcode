/* constraint -- all a-zA-Z */
int longestPalindrome(char *s)
{
        int cnt[52] = { 0 };
        for (int i = 0; s[i]; i++)
                if (islower(s[i]))
                        cnt[s[i] - 'a']++;
                else
                        cnt[s[i] - 'A' + 26]++;
        int len = 0, has_odd = 0;
        for (int i = 0; i < 52; i++)
                if (cnt[i] % 2 == 0)
                        len += cnt[i];
                else {
                        len += cnt[i] - 1;
                        has_odd = 1;
                }
        return len + has_odd;
}

