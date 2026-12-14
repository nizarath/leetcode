bool isPrefixString(char *s, char **words, int nwords)
{
        char **arr = malloc(nwords * sizeof(char *));
        for (int i = 0; i < nwords; i++) {
                arr[i] = malloc(2001);
                arr[i][0] = 0;
                for (int j = 0; j <= i; j++)
                        strcat(arr[i], words[j]);
        }
        bool ans = false;
        for (int i = 0; i < nwords; i++)
                if (!strcmp(s, arr[i])) {
                        ans = true;
                        break;
                }
        for (int i = 0; i < nwords; i++)
                free(arr[i]);
        free(arr);
        return ans;
}

