char *removeOuterParentheses(char *s)
{
        int n = strlen(s);
        char *res = malloc(n + 1);
        int top = 0;
        /* parsing */
        int par = 0;
        int start = 1;  /* start of last found primitive */
        for (int i = 0; s[i]; i++) {
                if (s[i] == '(')
                        par++;
                else
                        par--;
                if (par == 0) {
                        memcpy(res + top, s + start, i - start);
                        top += i - start;
                        start = i + 2;
                }
        }
        res[top] = 0;
        return res;
}

