/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {

private:

int get_pri(char c)
{
	if (c == '*' || c == '/')
		return 2;
	if (c == '+' || c == '-')
		return 1;
	return -1;
}

void in2post(const char *in_s, char *post_s)
{
	char op_stack[100];     /* also stores ( */
	int st_top = 0, out_top = 0;
	for (int i = 0; in_s[i]; i++) {
		char c = in_s[i];
		switch (c) {
		case '(':
			op_stack[st_top++] = c;
			break;
		case ')':
			while ((c = op_stack[--st_top]) != '(')
				post_s[out_top++] = c;
			break;
		case '+': case '-':
		case '*': case '/': {
			int pri = get_pri(c);
			while (st_top > 0) {
				char op = op_stack[st_top - 1];
				if (op == '(')
					break;
				if (get_pri(op) >= pri) {
					post_s[out_top++] = op;
					st_top--;
				} else
					break;
			}
			op_stack[st_top++] = c;
			break;
		}
		default:
			post_s[out_top++] = c;
		}
	}
	while (st_top > 0)
		post_s[out_top++] = op_stack[--st_top];
	post_s[out_top++] = 0;
}

Node *post2tree(char *post_s)
{
	Node *stack[100];
	int top = 0;
	for (int i = 0; post_s[i]; i++) {
		char c = post_s[i];
		switch (c) {
		case '+': case '-':
		case '/': case '*': {
			Node *r = stack[--top];
			Node *l = stack[--top];
			stack[top++] = new Node(c, l, r);
			break;
		}
		default:
			stack[top++] = new Node(c, NULL, NULL);
		}
	}
	return stack[0];
}

public:

Node *expTree(string str)
{
	char post_s[101];
	in2post(str.c_str(), post_s);
	return post2tree(post_s);
}
};

