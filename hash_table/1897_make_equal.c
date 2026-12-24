bool makeEqual(char **words, int n)
{
        int freq[26] = { 0 };
        for (int i = 0; i < n; i++)
                for (int j = 0; words[i][j]; j++)
                        freq[words[i][j] - 'a']++;
        for (int i = 0; i < 26; i++)
                if (freq[i] % n)
                        return false;
        return true;
}

