char *replaceDigits(char *s)
{       
        for (int i = 0; s[i]; i++)
                if (i % 2)
                        s[i] = s[i-1] + (s[i] - '0');
        return s;
}
