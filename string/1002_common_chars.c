static int noccur(char *s, int c)
{
        int n = 0;
        for (int i = 0; s[i]; i++)
                if (s[i] == c)
                        n++;
        return n;
}

char **commonChars(char **words, int nwords, int *nret)
{
        int common_freq[26] = { 0 };    /* 0 = not common */
        int top = 0;
        for (int i = 0; i < 26; i++) {
                int n = noccur(words[0], 'a' + i);
                for (int j = 1; j < nwords; j++) {
                        int n2 = noccur(words[j], 'a' + i);
                        if (n2 < n) 
                                n = n2;
                }
                common_freq[i] = n;
                top += n;
        }
        int N = top; 
        char **res = malloc(N * sizeof(char *));
        top = 0; 
        for (int i = 0; i < 26; i++)
                for (int j = 0; j < common_freq[i]; j++) {
                        char buf[2] = { i + 'a', 0 };
                        res[top++] = strdup(buf);
                }
        *nret = top;
        return res;
}

