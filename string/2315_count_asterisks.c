int countAsterisks(char *s)
{
        bool in = false;
        int nastr = 0;
        for (int i = 0; s[i]; i++)
                if (!in && s[i] == '*')
                        nastr++;
                else if (s[i] == '|')
                        in = !in;
        return nastr;
}

