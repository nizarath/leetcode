int minOperations(char **logs, int n)
{
        int lev = 0;
        for (int i = 0; i < n; i++)
                if (!strcmp(logs[i], "../")) {
                        if (lev > 0)
                                lev--;
                } else if (strcmp(logs[i], "./")) 
                        lev++;
        return lev;
}
