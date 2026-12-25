bool wordPattern(char *pattern, char *s)
{
        char *w[26] = { 0 };    /* words to which letters of pattern are mapped */
        char next_word[3001];   /* whole s in worst case */
        bool res = true;
        for (int i = 0; pattern[i]; i++) {
                /* unmatched early finishing of s */
                if (!*s) {
                        res = false;
                        break;
                }
                /* fetch another word */
                int top = 0;
                for (; isalpha(*s); s++)
                        next_word[top++] = *s;
                next_word[top] = 0;
                if (*s)         /* skip space */
                        s++;
                int idx = pattern[i] - 'a';
                if (!w[idx]) {  /* must ensure none else maps to this word */
                        for (int j = 0; j < 26; j++)
                                if (w[j] && !strcmp(w[j], next_word)) {
                                        res = false;
                                        break;
                                }
                        if (!res)
                                break;
                        w[idx] = strdup(next_word);
                } else if (strcmp(w[idx], next_word)) {
                        res = false;
                        break;
                }
        }
        /* unmatched early finishing of pattern */
        if (*s)
                res = false;
        for (int i = 0; i < 26; i++)
                if (w[i])
                        free(w[i]);
        return res;
}

