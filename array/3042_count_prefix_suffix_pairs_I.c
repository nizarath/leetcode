static bool is_pref_suf(char *part, char *str)
{
        int l1 = strlen(part);
        int l2 = strlen(str);
        if (l1 > l2)
                return false;
        return !strncmp(str, part, l1) && !strncmp(str + l2 - l1, part, l1);
}

int countPrefixSuffixPairs(char **words, int nwords)
{
        int npairs = 0;
        for (int i = 0; i < nwords - 1; i++)
                for (int j = i + 1; j < nwords; j++)
                        if (is_pref_suf(words[i], words[j]))
                                npairs++;
        return npairs;
}

