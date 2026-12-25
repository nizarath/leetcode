bool isIsomorphic(char *s, char *t)
{
        char map[128] = { 0 };
        char mapped[128] = { 0 };
        for (int i = 0; s[i]; i++)
                if (!map[s[i]]) {
                        if (mapped[t[i]])
                                return false;
                        map[s[i]] = t[i];
                        mapped[t[i]] = 1;
                } else if (map[s[i]] != t[i])
                        return false;
        return true;
}

