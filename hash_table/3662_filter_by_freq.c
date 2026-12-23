char *filterCharacters(char *s, int k)
{
        int freq[26] = { 0 };
        int i;
        for (i = 0; s[i]; i++)
                freq[s[i] - 'a']++;
        char *res = malloc(i + 1);
        int top = 0;
        for (i = 0; s[i]; i++)
                if (freq[s[i] - 'a'] < k)
                        res[top++] = s[i];
        res[top] = 0;
        return res;
}

