static char pal_str[200001];
bool isPalindrome(char *s)
{
        int len = 0;
        for (int i = 0; s[i]; i++) {
                if (isupper(s[i]))
                        pal_str[len++] = tolower(s[i]);
                else if (islower(s[i]) || isdigit(s[i]))
                        pal_str[len++] = s[i];
        }
        pal_str[len] = 0;
        for (int i = 0, j = len - 1; i < j; i++, j--)
                if (pal_str[i] != pal_str[j])
                        return false;
        return true;
}

