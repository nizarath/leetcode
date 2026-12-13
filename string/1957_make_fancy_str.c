char *makeFancyString(char *s)
{
        char *res = malloc(strlen(s) + 1);
        int top = 0;
        for (int i = 0; s[i]; ) {
                int j;
                for (j = i; s[j] && s[j] == s[i] && j - i < 2; j++)
                        res[top++] = s[j];
                for (; s[j] && s[j] == s[i]; j++)
                        ;
                i = j;
        }
        res[top] = 0;
        return res;
}

