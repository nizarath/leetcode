/* ------------------ longest absolute file path ---------------- */
static int top;

static int getlevel(char *input)
{
        if (!input[top])        /* very last one */
                return -1;
        if (top == 0)
                return 0;
        int level = 0;
        top++;          /* skip \n */
        for (; input[top] == '\t'; top++)
                level++;
        return level;
}

static int gettoken(char *input, bool *isfile)
{
        *isfile = false;
        int len = 0;
        for (; input[top] && input[top] != '\n'; top++) {
                if (input[top] == '.')
                        *isfile = true;
                len++;
        }
        return len;
}

static int path_walk(char *input, int level)
{
        bool isfile = false;
        int len = (level == -1) ? 0 : gettoken(input, &isfile);
        int max_len = 0;
        int next_lev;

        while ((next_lev = getlevel(input)) > level) {  /* == level + 1 */
                int next_len = path_walk(input, next_lev);
                if (next_len > max_len)
                        max_len = next_len;
        }
        if (next_lev >= 0)      /* rewind \n and next_lev \t-s if not EOF */
                top -= (next_lev + 1);
        if (isfile)
                return len;
        if (level == -1)
                return max_len;
        return max_len > 0 ? len + 1 + max_len : 0;
}

int lengthLongestPath(char *input)
{
        top = 0;
        return path_walk(input, -1);
}

