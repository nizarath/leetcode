char *toLowerCase(char *s)
{
        s = strdup(s);
        for (int i = 0; s[i]; i++)
                if (s[i] >= 'A' && s[i] <= 'Z')
                        s[i] += 32;
        return s;
}

