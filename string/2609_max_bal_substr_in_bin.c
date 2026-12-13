static bool is_balanced(char *s, int n)
{
        for (int i = 0; i < n/2; i++)
                if (s[i] == '1')
                        return false;
        for (int i = n/2; i < n; i++)
                if (s[i] == '0')
                        return false;
        return true;
}

int findTheLongestBalancedSubstring(char *s)
{
        int n = strlen(s);
        int max_len = 0;
        for (int i = 2; i <= n; i += 2)
                for (int j = 0; i + j <= n; j++)
                        if (is_balanced(s + j, i) && i > max_len)
                                max_len = i;
        return max_len;
}
