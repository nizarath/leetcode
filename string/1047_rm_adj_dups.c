#define NMAX    100000
char *removeDuplicates(char *s)
{
        char *stack = malloc(NMAX + 1);
        int top = 0;
        for (int i = 0; s[i]; i++) {
                if (top == 0 || stack[top - 1] != s[i])
                        stack[top++] = s[i];
                else
                        top--;
        }
        stack[top] = 0;
        return stack;
}

