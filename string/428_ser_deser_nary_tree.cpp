
/*
class Node {
public:
int val;
vector<Node*> children;

Node() {}

Node(int _val)
{
        val = _val;
}

Node(int _val, vector<Node*> _children)
{
        val = _val;
        children = _children;
}
};
*/

class Codec {
private:
static void do_serialize(Node *node, char *s, int *top)
{
#define OPENPAR()               s[(*top)++] = '(';
#define CLOSEPAR()              s[(*top)++] = ')';
        if (node == NULL)
                return;
        *top += sprintf(s + *top, "%d", node->val);
        OPENPAR();
        for (int i = 0; i < node->children.size(); i++)
                do_serialize(node->children[i], s, top);
        CLOSEPAR();
#undef OPENPAR
#undef CLOSEPAR
}

struct Node *do_deserialize(const char *s, int len)
{
        if (len == 0)
                return NULL;
        struct Node *node = new Node();
        int start, opened, i;
        sscanf(s, "%d%n", &node->val, &start);
        /* start is first ( and len-1 is last ) */
        for (i = start + 1; i < len - 1; ) {
                int child_start = i;
                while (s[i] != '(')
                        i++;
                opened = 1;
                for (i++; opened > 0; i++)
                        if (s[i] == '(')
                                opened++;
                        else if (s[i] == ')')
                                opened--;
                node->children.push_back(do_deserialize(s + child_start, i - child_start));
        }
        return node;
}

public:
string serialize(Node *root)
{
        char s[100000];
        int top = 0;
        do_serialize(root, s, &top);
        s[top] = 0;
        return string(s);
}

Node *deserialize(string data)
{
        return do_deserialize(data.c_str(), data.size());
}
};
