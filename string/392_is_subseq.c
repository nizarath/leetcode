bool isSubsequence(char *s, char *t)
{
        int top = 0;
        for (; *t && s[top]; t++)
                if (*t == s[top])
                        top++;
        return s[top] == 0;
}

