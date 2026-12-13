int percentageLetter(char *s, char letter)
{
        int i, n = 0;
        for (i = 0; s[i]; i++)
                if (s[i] == letter)
                        n++;
        return n * 100 / i;
}
