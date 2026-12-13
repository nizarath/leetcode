int titleToNumber(char *title)
{
        int n = 0;
        for (int i = 0; title[i]; i++)
                n = 26 * n + (title[i] - 'A' + 1);
        return n;
}

