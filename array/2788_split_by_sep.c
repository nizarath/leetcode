static int split_and_copy(char **res, int top, char *word, char sep)
{
        bool in_block = false;
        int bstart;
        char buf[101];
        for (int i = 0; ; i++) {
                char c = word[i];
                if (!in_block && (c != sep && c)) {
                        in_block = true;
                        bstart = i;
                } else if (in_block && (c == sep || !c)) {
                        in_block = false;
                        memcpy(buf, word + bstart, i - bstart);
                        buf[i - bstart] = 0;
                        res[top++] = strdup(buf);
                }
                if (!c)
                        break;
        }
        return top;
}

char **splitWordsBySeparator(char **words, int n, char sep, int *nret)
{
        char **res = malloc(10000 * sizeof(char *));
        int top = 0;
        for (int i = 0; i < n; i++)
                top = split_and_copy(res, top, words[i], sep);
        *nret = top;
        return res;
}

