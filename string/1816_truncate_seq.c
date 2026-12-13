char *truncateSentence(char *s, int k)
{
        bool in_word = false;
        char buf[501];
        int wstart, nword = 0, i;
        char **words = malloc(251 * sizeof(char *));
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
        int len = i;
        char *res = malloc(len + 1);
        int top = 0;
        for (int i = 0; i < k; i++) {
                char *word = words[i];
                int wlen = strlen(word);
                memcpy(res + top, word, wlen);
                top += wlen;
                res[top++] = ' ';
        }
        res[--top] = 0;
        for (int i = 0; i < nword; i++)
                free(words[i]);
        free(words);
        return res;
}
