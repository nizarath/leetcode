int findLUSlength(char *a, char *b)
{
        if (!strcmp(a, b))
            return -1;
        int l1 = strlen(a);
        int l2 = strlen(b);
        return l1 > l2 ? l1 : l2;
}
