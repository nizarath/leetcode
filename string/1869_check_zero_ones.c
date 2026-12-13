bool checkZeroOnes(char *s)
{
        int max0 = 0, max1 = 0, j;
        for (int i = 0; s[i]; i = j)
                if (s[i] == '0') {
                        for (j = i + 1; s[j] == '0'; j++)
                                ;
                        if (j - i > max0)
                                max0 = j - i;
                } else {
                        for (j = i + 1; s[j] == '1'; j++)
                                ;
                        if (j - i > max1)
                                max1 = j - i;
                }
        return max1 > max0;
}
