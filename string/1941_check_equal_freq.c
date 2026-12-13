bool areOccurrencesEqual(char *s)
{
        int freq[26] = { 0 };
        for (int i = 0; s[i]; i++)
                freq[s[i] - 'a']++;
        int val = -1;
        for (int i = 0; i < 26; i++)
                if (freq[i]) {
                        if (val == -1)
                                val = freq[i];
                        else if (freq[i] != val)
                                return false;
                }
        return true;
}
