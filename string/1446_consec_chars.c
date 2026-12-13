int maxPower(char *s)
{
        /* maximum length of consec. substrings of i+'a' */
        int power[26] = { 0 };
        for (int i = 0; s[i]; ) {
                char c = s[i];
                int n = 1;      /* length of current subs. */
                int j;
                for (j = i + 1; s[j] == s[i]; j++)
                        n++;
                i = j;
                if (n > power[c - 'a'])
                        power[c - 'a'] = n;
        }
        int max_power = 0;
        for (int i = 0; i < 26; i++)
                if (power[i] > max_power)
                        max_power = power[i];
        return max_power;
}

