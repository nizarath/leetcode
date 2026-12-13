static int w_cmp(const void *a, const void *b)
{
        char *as = *(char **)a;
        char *bs = *(char **)b;
        int i;
        for (i = 0; !isdigit(as[i]); i++)
                ;
        char n1 = as[i];
        for (i = 0; !isdigit(bs[i]); i++)
                ;
        char n2 = bs[i];
        return (n1 > n2) - (n1 < n2);
}

char *sortSentence(char *s)
{
        bool in_word = false;
        char buf[201];
        int wstart, nword = 0, i;
        char *words[9] = { NULL };
        for (i = 0; ; i++) {
                char c = s[i];
                if (!in_word && c != ' ' && c) {
                        in_word = true;
                        wstart = i;
                } else if (in_word && (c == ' ' || !c)) {
                        in_word = false;
                        memcpy(buf, s + wstart, i - wstart);
                        buf[i - wstart] = 0;
                        words[nword++] = strdup(buf);
                }
                if (!c)
                        break;
        }
        qsort(words, nword, sizeof(char *), w_cmp);
        int len = i;
        char *res = malloc(len + 1);
        int top = 0;
        for (int i = 0; i < nword; i++) {
                char *word = words[i];
                int wlen = strlen(word);
                word[--wlen] = 0;
                memcpy(res + top, word, wlen);
                top += wlen;
                res[top++] = ' ';
        }
        res[--top] = 0;
        for (int i = 0; i < nword; i++)
                free(words[i]);
        return res;
}
