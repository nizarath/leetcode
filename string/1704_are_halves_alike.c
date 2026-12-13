static bool is_vowel(char c)
{
        return strchr("aeiouAEIOU", c) != NULL;
}

bool halvesAreAlike(char *s)
{
        int l = strlen(s);
        int n1 = 0, n2 = 0;
        for (int i = 0; i < l/2; i++) {
                if (is_vowel(s[i]))
                        n1++;
                if (is_vowel(s[i + l/2]))
                        n2++;
        }
        return n1 == n2;
}

