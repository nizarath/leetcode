class Node {
public:
virtual ~Node () {};
virtual int evaluate() const = 0;
protected:
};

class exp_node : public Node {
public:
int val;
Node *left;
Node *right;

exp_node(int v, Node *l = NULL, Node *r = NULL)
{
	val = v;
	left = l;
	right = r;
}

int evaluate(void) const
{
	if (!left && !right)
		return val;
	int lval = left->evaluate();
	int rval = right->evaluate();
	if (val == '+')
		return lval + rval;
	if (val == '-')
		return lval - rval;
	if (val == '*')
		return lval * rval;
	return lval / rval;
}
};

class TreeBuilder {
public:
Node* buildTree(vector<string>& postfix)
{
	Node *stack[100];
	int top = 0, len = postfix.size();
	for (int i = 0; i < len; i++) {
		const char *s = postfix[i].c_str();
		switch (s[0]) {
		case '+': case '-':
		case '/': case '*': {
			Node *r = stack[--top];
			Node *l = stack[--top];
			stack[top++] = new exp_node(s[0], l, r);
			break;
		}
		default:
			stack[top++] = new exp_node(atoi(s), NULL, NULL);
		}
	}
	return stack[0];
}
};
