char *reversePrefix(char *s, int n)
{
        for (int i = 0; i < n/2; i++) {
                char b = s[i];
                s[i] = s[n-i-1];
                s[n-i-1] = b;
        }
        return s;
}

