struct tnode {
        char name[32];
        int ver;
        struct tnode *left, *right;
};

static struct tnode *bst_find(struct tnode *root, const char *name)
{
        while (root) {
                int cmp = strcmp(name, root->name);
                if (cmp == 0)
                        return root;
                root = (cmp < 0) ? root->left : root->right;
        }
        return NULL;
}

/* returns new version */
static void bst_insert(struct tnode **root, const char *name, int ver)
{
        struct tnode **cur;
        for (cur = root; *cur; ) {
                int cmp = strcmp(name, (*cur)->name);
                if (cmp == 0) {
                        (*cur)->ver = ver;
                        return;
                }
                cur = (cmp < 0) ? &(*cur)->left : &(*cur)->right;
        }
        *cur = calloc(1, sizeof(struct tnode));
        strcpy((*cur)->name, name);
        (*cur)->ver = ver;
}

static void free_tree(struct tnode *root)
{
        if (root == NULL)
                return;
        free_tree(root->left);
        free_tree(root->right);
        free(root);
}

/* TODO: understand this better */
/* O(NlogN) */
char **getFolderNames(char **names, int n, int *nret)
{
        *nret = n;
        char **res = malloc(n * sizeof(char *));
        struct tnode *root = NULL;
        for (int i = 0; i < n; i++) {
                res[i] = malloc(32);
                struct tnode *node = bst_find(root, names[i]);
                if (!node) {
                        strcpy(res[i], names[i]);
                        bst_insert(&root, names[i], 1);
                } else {
                        int k = node->ver;
                        while (1) {
                                sprintf(res[i], "%s(%d)", names[i], k);
                                if (!bst_find(root, res[i]))
                                        break;
                                k++;
                        }
                        node->ver = k + 1;
                        bst_insert(&root, res[i], 1);
                }
        }
        free_tree(root);
        return res;
}

