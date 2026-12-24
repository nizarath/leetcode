char **findWords(char **words, int nwords, int *nret)
{
        char *rows[] = { "qwertyuiop", "asdfghjkl", "zxcvbnm" };
        int nrows = sizeof(rows) / sizeof(rows[0]);
        char **res = malloc(nwords * sizeof(char *));
        int top = 0;
        for (int i = 0; i < nwords; i++) {
                int match = 0;  /* bit 0 is rows[0], and so on */
                for (int j = 0; words[i][j]; j++) {
                        char c = tolower(words[i][j]);
                        for (int k = 0; k < nrows; k++)
                                if (strchr(rows[k], c))
                                        match |= (1 << k);
                }
                if (match == 1 || match == 2 || match == 4)
                        res[top++] = strdup(words[i]);
        }
        *nret = top;
        return res;
}

