static void str_rev(char *s)
{
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

char *convertToBase7(int num)
{
        char s[15];
        int top = 0;
        int sign = 0;
        if (num < 0) {
                sign = 1;
                num = -num;
        }
        do {
                s[top++] = num % 7 + '0';
                num /= 7;
        } while (num > 0);
        if (sign)
                s[top++] = '-';
        s[top++] = 0;
        str_rev(s);
        return strdup(s);
}

