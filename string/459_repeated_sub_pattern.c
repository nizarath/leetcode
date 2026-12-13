bool repeatedSubstringPattern(char *s)
{
        int N = strlen(s);
        for (int n = 1; n <= N/2; n++) {
                if (N % n)
                        continue;
                bool match = true;
                for (int i = n; i < N; i++)
                        if (s[i] != s[i - n]) {
                                match = false; /* not this n */
                                break;
                        }       
                if (match)
                        return true;
        }
        return false;
}

