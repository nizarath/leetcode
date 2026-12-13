int myAtoi(char *s)
{
        for (; *s == ' ' && *s; s++)
                ;
        int neg = 0;
        if (*s == '-') {
                neg = 1;
                s++;
        } else if (*s == '+')
                s++;
        for (; *s == '0'; s++)
                ;
        int64_t n = 0;
        int64_t max_neg = 1U << 31;
        int64_t max_pos = (1U << 31) - 1;
        for (; *s >= '0' && *s <= '9'; s++) {
                n = 10*n + *s - '0';
                if (neg && n > max_neg)
                        return (int)-max_neg;
                if (!neg && n > max_pos)
                        return (int)max_pos;
        }
        return neg ? (int)-n : (int)n;
}

