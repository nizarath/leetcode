/* -------------------------- reverse strings --------------------- */
/* TODO: make in-place O(1) space */
char *reverseWords(char *s)
{
        int top = 0, i;
        short pos[10100];       /* at most len/2 words, remember their start and end */
        int inword = 0;
        for (i = 0; s[i]; i++) {
                if (s[i] != ' ' && !inword) {
                        inword = 1;
                        pos[top++] = i;
                } else if (s[i] == ' ' && inword) {
                        inword = 0;
                        pos[top++] = i;
                }
        }
        if (inword)
                pos[top++] = i;
        char *rev = malloc(i + 1);
        int at = 0;
        for (int i = top - 2; i >= 0; i -= 2) {
                int wlen = pos[i+1] - pos[i];
                memcpy(rev + at, s + pos[i], wlen);
                at += wlen;
                rev[at++] = ' ';
        }
        rev[at > 0 ? at-1 : 0] = 0;
        return rev;
}

