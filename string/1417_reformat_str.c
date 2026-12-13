char *reformat(char *s)
{
        int ndig = 0, nlet = 0;
        for (int i = 0; s[i]; i++)
                if (isdigit(s[i]))
                        ndig++;
                else
                        nlet++;
        if (abs(ndig - nlet) > 1)
                return strdup("");
        char *res = malloc(strlen(s) + 1);
        int d = (ndig >= nlet) ? 0 : 1; /* next digit insertion */
        int l = 1 - d;  /* next letter insertion */
        int i;
        for (i = 0; s[i]; i++)
                if (isdigit(s[i])) {
                        res[d] = s[i];
                        d += 2;
                } else {
                        res[l] = s[i];
                        l += 2;
                }
        res[i] = 0;
        return res;
}

