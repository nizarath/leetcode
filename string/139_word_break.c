/* stores if breaking from given pos was successful, -1 at start */
static int word_memo[300];
static int wlens[1000];

static bool do_wbreak(char *s, char **dict, int nwords, int i)
{
        if (!s[i])
                return true;
        if (word_memo[i] != -1)
                return word_memo[i];
        bool res = false;
        for (int j = 0; j < nwords; j++)
                if (!strncmp(s + i, dict[j], wlens[j])) {
                        res = do_wbreak(s, dict, nwords, i + wlens[j]);
                        if (res)
                                break;
                }
        word_memo[i] = res;
        return res;
}

bool wordBreak(char *s, char **dict, int nwords)
{
        memset(word_memo, -1, sizeof(word_memo));
        memset(wlens, 0, sizeof(wlens));
        for (int i = 0; i < nwords; i++)
                wlens[i] = strlen(dict[i]);
        return do_wbreak(s, dict, nwords, 0);
}

