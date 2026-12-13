int numOfStrings(char **patterns, int npat, char *word)
{
        int n = 0;
        for (int i = 0; i < npat; i++)
                if (strstr(word, patterns[i]))
                        n++;
        return n;
}

