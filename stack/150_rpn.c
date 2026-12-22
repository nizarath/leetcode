int evalRPN(char **tokens, int ntokens)
{
        int *stack = malloc(ntokens * sizeof(int));
        int top = 0, a, b;
        for (int i = 0; i < ntokens; i++) {
                if (tokens[i][1]) {
                        stack[top++] = atoi(tokens[i]);
                        continue;
                }
                switch (tokens[i][0]) {
                case '+': 
                        a = stack[--top];
                        b = stack[--top];
                        stack[top++] = a + b;
                        break;
                case '-': 
                        a = stack[--top];
                        b = stack[--top];
                        stack[top++] = b - a;
                        break;
                case '/': 
                        a = stack[--top];
                        b = stack[--top];
                        stack[top++] = b / a;
                        break;
                case '*': 
                        a = stack[--top];
                        b = stack[--top];
                        stack[top++] = a * b;
                        break;
                default:        /* SINGLE-DIGIT numbers!!!!! */
                        stack[top++] = atoi(tokens[i]);
                }
        }
        int res = stack[--top];
        /* top must be 0 */
        free(stack);
        return res;
}

