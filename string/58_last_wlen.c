/* >= 1 word guaranteed */
int lengthOfLastWord(char *s)
{
        int i = strlen(s) - 1;
        for (; s[i] == ' '; i--)
                ;
        int len = 0;
        for (; i >= 0 && s[i] != ' '; i--)
                len++;
        return len;
}

