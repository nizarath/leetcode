/* n-bit 2-complement negative = 2^n - abs */
static void str_rev(char *s)
{
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1];
                s[len-i-1] = b;
        }
}

char *toHex(int num)
{
        uint32_t val = num;
        char lookup[] = "0123456789abcdef";
        char buf[10];
        int i = 0;
        do {
                buf[i++] = lookup[(val % 16) & 0xf];
                val /= 16;
        } while (val);
        buf[i] = 0;
        str_rev(buf);
        return strdup(buf);
}

