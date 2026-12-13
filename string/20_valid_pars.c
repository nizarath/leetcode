/* --------------- valid parentheses task ---------------- */

static char stck[10000];
static int top;

static inline int is_open(char c)
{
        return c == '(' || c == '{' || c == '[';
}

static inline char match_close(char c)
{
        switch (c) {
        case ')':
                return '(';
        case ']':
                return '[';
        case '}':
                return '{';
        }
        return -1;
}

/* s non-empty, contains (){}[] only */
bool isValid(char *s)
{
        top = 0;
        for (; *s; s++)
                if (is_open(*s))
                        stck[top++] = *s;
                else if (top == 0 || stck[--top] != match_close(*s))
                        return false;
        return top == 0;        /* unfinished not allowed */
}

