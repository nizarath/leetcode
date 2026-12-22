struct elem {
        bool seen;
        struct Node *node;
};      

int *postorder(struct Node *root, int *nret)
{
        if (!root) {
                *nret = 0;
                return NULL;
        }       
        struct elem *stack = malloc(10000 * sizeof(*stack));
        int *res = malloc(10000 * sizeof(int)), res_top = 0, st_top = 0;
        stack[st_top++] = (struct elem){ false, root };
        while (st_top > 0) {
                struct elem elem = stack[--st_top];
                if (!elem.seen) {
                        elem.seen = true;
                        stack[st_top++] = elem;
                        for (int i = elem.node->numChildren - 1; i >= 0; i--)
                                stack[st_top++] = (struct elem) { false, elem.node->children[i] };
                } else
                        res[res_top++] = elem.node->val;
        }
        *nret = res_top;
        free(stack);
        return res;
}

