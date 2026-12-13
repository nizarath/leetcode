static void str_rev(char *s)
{
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

char *thousandSeparator(int num)
{
        char s[20];
        int top = 0;    /* for s */
        int pos = 0;    /* same but in input */
        do {
                if (pos && pos % 3 == 0)
                        s[top++] = '.';
                s[top++] = num % 10 + '0';
                num /= 10;
                pos++;
        } while (num > 0);
        s[top++] = 0;
        str_rev(s);
        return strdup(s);
}

