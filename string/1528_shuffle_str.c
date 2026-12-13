char *restoreString(char *s, int *indices, int n)
{
        char *res = malloc(n + 1);
        for (int i = 0; i < n; i++)
                res[indices[i]] = s[i];
        res[n] = '\0';
        return res;  
}
