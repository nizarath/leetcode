static bool is_nice(char *s, int from, int len)
{
        int lfreq[26] = { 0 };
        int ufreq[26] = { 0 };
        for (int i = from; i < from + len; i++)
                if (islower(s[i]))
                        lfreq[s[i] - 'a']++;
                else
                        ufreq[s[i] - 'A']++;
        for (int i = 0; i < 26; i++)
                if ((lfreq[i] > 0) != (ufreq[i] > 0))
                        return false;
        return true;
}

char *longestNiceSubstring(char *s)
{
        int N = strlen(s);
        int longest_from = 0;
        int longest_len = 0;
        for (int i = 0; i < N; i++)
                for (int l = longest_len + 1; i + l <= N; l++)
                        if (is_nice(s, i, l)) {
                                longest_from = i;
                                longest_len = l;
                        }
        char *res = malloc(longest_len + 1);
        memcpy(res, s + longest_from, longest_len);
        res[longest_len] = 0;
        return res;
}

