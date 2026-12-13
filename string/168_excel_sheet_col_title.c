static void str_rev(char *s)
{
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

/* basically converting to 26-base system without 0 */
char *convertToTitle(int n)
{
        char *res = malloc(11);
        int top = 0;
        while (n > 0) {
                n--;
                res[top++] = (n % 26) + 'A';
                n /= 26;
        }
        res[top] = 0;
        str_rev(res);
        return res;
}

