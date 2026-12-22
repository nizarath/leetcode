char *parseTernary(char *expr)
{
	int n = strlen(expr);
	char *stack = malloc(n);
	int top = 0;
	for (int i = n - 1; i >= 0; i--) {
		char c = expr[i];
		if (c == '?') {
			char tval = stack[--top];
			char fval = stack[--top];
			stack[top++] = expr[i-1] == 'T' ? tval : fval;
			i--;
		} else if (c != ':')
			stack[top++] = c;
	}
	char res[] = { stack[0], 0 };
	free(stack);
	return strdup(res);
}
