/* beginning is exactly same as in some other tasks gathering words, like
 * "check if word is prefix of word in sentence" or similar
 */
char *reorderSpaces(char *text)
{
        /* common part */
        int len = strlen(text); /* len will be used in the specific part */
        char **words = malloc(len * sizeof(char *));
        int nwords = 0;
        bool in_word = false;
        int wstart;
        char c = '$';   /* whatever */
        int nspaces = 0;
        for (int i = 0; c; i++) {
                c = text[i];
                if (!in_word && isalpha(c)) {
                        in_word = true;
                        wstart = i;
                } else if (in_word && (c == ' ' || !c)) {
                        in_word = false;
                        words[nwords] = malloc(i - wstart + 1);
                        memcpy(words[nwords], text + wstart, i - wstart);
                        words[nwords][i - wstart] = 0;
                        nwords++;
                }
                if (c == ' ')
                        nspaces++;
        }
        /* specific part */
        char *res = malloc(len + 1);
        int block = (nwords == 1) ? 0 : nspaces / (nwords - 1);
        int remain = (nwords == 1) ? nspaces : nspaces % (nwords - 1);
        int top = 0;
        for (int i = 0; i < nwords; i++) {
                int wlen = strlen(words[i]);
                memcpy(res + top, words[i], wlen);
                if (i < nwords - 1) {
                        memset(res + top + wlen, ' ', block);
                        top += wlen + block;
                } else {
                        memset(res + top + wlen, ' ', remain);
                        top += wlen + remain;
                }
        }
        res[top] = 0;
        /* dealloc */
        for (int i = 0; i < nwords; i++)
                free(words[i]);
        free(words);
        return res;
}

