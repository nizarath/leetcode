char **stringMatching(char **words, int nwords, int *nret)
{
        char **res = malloc(100 * sizeof(char *));
        int top = 0;
        for (int i = 0; i < nwords; i++)
                for (int j = 0; j < nwords; j++) {
                        if (i == j)
                                continue;
                        if (strstr(words[j], words[i])) {
                                res[top++] = strdup(words[i]);
                                break;
                        }
                }
        *nret = top;
        return res;
}

