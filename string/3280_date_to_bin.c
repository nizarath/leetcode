static void str_rev(char *s)
{
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

static int to_bin(int n, char *buf)
{
        int top = 0;
        do {
                buf[top++] = n % 2 + '0';
                n /= 2;
        } while (n);
        buf[top] = 0;
        str_rev(buf);
        return top;
}

char *convertDateToBinary(char *date)
{
        int y, m, d;
        sscanf(date, "%d-%d-%d", &y, &m, &d);
        char buf[30];
        int top = to_bin(y, buf);
        buf[top++] = '-';
        top += to_bin(m, buf + top);
        buf[top++] = '-';
        top += to_bin(d, buf + top);
        return strdup(buf);
}

