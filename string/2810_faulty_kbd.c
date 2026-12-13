static void str_rev(char *s, int len)
{
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

char *finalString(char *s)
{
        int len = strlen(s);
        char *res = malloc(len + 1);
        int top = 0;
        for (int i = 0; i < len; i++)
                if (s[i] != 'i')
                        res[top++] = s[i];
                else
                        str_rev(res, top);
        res[top++] = 0;
        return res;
}
