char *addSpaces(char *s, int *spaces, int nspaces)
{
        int len = strlen(s);
        char *res = malloc(len + nspaces + 1);
        int space_idx = 0, top = 0;
        for (int i = 0; i < len; i++) {
                if (space_idx < nspaces && i == spaces[space_idx]) {
                        res[top++] = ' ';
                        space_idx++;
                }
                res[top++] = s[i];
        }
        res[top] = 0;
        return res;
}

