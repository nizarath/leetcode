/* same as usual reversal but skipping non-letter */
char *reverseOnlyLetters(char *s)
{
        int len = strlen(s);
        if (len < 2)
                return s;
        for (char *p1 = s, *p2 = s + len - 1; p1 < p2; p1++, p2--) {
                while (p1 < p2 && !isalpha(*p1))
                        p1++;
                while (p1 < p2 && !isalpha(*p2))
                        p2--;
                if (p1 >= p2)
                        break;
                char b = *p1;
                *p1 = *p2;
                *p2 = b;
        }
        return s;
}

