/* ------------- interleaving --------------- */
/* TODO: solve with O(len of s2) */

static int memo[101][101];      /* -1 means unvisited */

static bool do_interleave(char *s1, int len1, char *s2, int len2, char *s3, int i, int j)
{
        if (i == len1 && j == len2)
                return true;
        if (memo[i][j] != -1)
                return memo[i][j] == 1;
        bool res = false;
        if (i < len1 && s1[i] == s3[i + j])
                res = do_interleave(s1, len1, s2, len2, s3, i+1, j);
        if (!res && j < len2 && s2[j] == s3[i + j])
                res = do_interleave(s1, len1, s2, len2, s3, i, j+1);
        memo[i][j] = res;
        return res;
}

bool isInterleave(char *s1, char *s2, char *s3)
{
        int len1 = strlen(s1);
        int len2 = strlen(s2);
        if (len1 + len2 != strlen(s3))
                return false;
        memset(memo, -1, sizeof(memo));
        return do_interleave(s1, len1, s2, len2, s3, 0, 0);
}

