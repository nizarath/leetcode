char findTheDifference(char *s, char *t)
{
        int s_cnt[26] = { 0 };
        int t_cnt[26] = { 0 };
        int i;
        for (i = 0; s[i]; i++) {
                s_cnt[s[i] - 'a']++;
                t_cnt[t[i] - 'a']++;
        }
        t_cnt[t[i] - 'a']++;
        for (i = 0; i < 26; i++)
                if (t_cnt[i] == s_cnt[i] + 1) /* or any other rule */
                        return 'a' + i;
        return 0;       /* cannot happen */
}

