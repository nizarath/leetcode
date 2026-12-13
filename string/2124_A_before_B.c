bool checkString(char *s)
{
        bool b_found = false;
        for (int i = 0; s[i]; i++)
                if (s[i] == 'a' && b_found)
                        return false;
                else if (s[i] == 'b' && !b_found)
                        b_found = true;
        return true;
}

