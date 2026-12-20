char *longestCommonPrefix(char **strs, int n)
{
        char buf[201];
        int i;
        for (i = 0; ; i++) {
                char c = strs[0][i];
                for (int j = 0; j < n; j++)
                        if (strs[j][i] != c) {
                                buf[i] = 0;
                                return strdup(buf);
                        }
                buf[i] = c;
                if (!c)
                        break;
        }
        buf[i] = 0;
        return strdup(buf);
}

