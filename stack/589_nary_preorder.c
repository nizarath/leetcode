int *preorder(struct Node *root, int *nret)
{
        if (!root) {
                *nret = 0;
                return NULL;
        }
        struct Node **stack = malloc(10000 * sizeof(*stack));
        int *res = malloc(10000 * sizeof(int)), res_top = 0, st_top = 0;
        stack[st_top++] = root;
        while (st_top > 0) {
                struct Node *node = stack[--st_top];
                res[res_top++] = node->val;
                for (int i = node->numChildren - 1; i >= 0; i--)
                        stack[st_top++] = node->children[i];
        }
        *nret = res_top;
        free(stack);
        return res;
}

