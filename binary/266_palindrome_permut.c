bool canPermutePalindrome(char *s)
{       
        int freq[26] = { 0 };
        for (int i = 0; s[i]; i++)
                freq[s[i] - 'a']++;
        bool nodd = false;
        for (int i = 0; i < 26; i++)
                if (freq[i] % 2) {
                        if (nodd)
                                return false;
                        nodd = true;
                }
        return true;
}

