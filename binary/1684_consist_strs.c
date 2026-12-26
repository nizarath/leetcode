int countConsistentStrings(char *allowed, char **words, int nwords)
{
        int n_ok = 0;
        for (int i = 0; i < nwords; i++)
                if (strspn(words[i], allowed) == strlen(words[i]))
                        n_ok++;
        return n_ok;
}

