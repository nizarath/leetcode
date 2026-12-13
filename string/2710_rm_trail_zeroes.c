char *removeTrailingZeros(char *num)
{
        int i;
        for (i = 0; num[i]; i++)
                ;
        for (i--; i >= 0 && num[i] == '0'; i--)
                ;
        num[i+1] = 0;
        return num;
}
