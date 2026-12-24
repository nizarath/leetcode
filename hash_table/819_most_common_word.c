struct tnode {
        char *val;
        int freq;
        struct tnode *left, *right;
};

static struct tnode *bst_insert(struct tnode *root, char *val)
{
        if (root == NULL) {
                root = calloc(1, sizeof(*root));
                root->val = strdup(val);
                root->freq = 1;
                return root;
        }
        int cmp = strcmp(val, root->val);
        if (cmp == 0)
                root->freq++;
        else if (cmp < 0)
                root->left = bst_insert(root->left, val);
        else if (cmp > 0)
                root->right = bst_insert(root->right, val);
        return root;
}

struct tnode *most_common(struct tnode *root)
{
        if (!root)
                return NULL;
        struct tnode *lmost = most_common(root->left);
        struct tnode *rmost = most_common(root->right);
        if (lmost == NULL && rmost == NULL)
                return root;
        if (lmost == NULL)
                return root->freq > rmost->freq ? root : rmost;
        if (rmost == NULL)
                return root->freq > lmost->freq ? root : lmost;
        struct tnode *most = lmost->freq > rmost->freq ? lmost : rmost;
        return most->freq > root->freq ? most : root;
}

bool is_banned(char **banned, int n, char *word)
{
        for (int i = 0; i < n; i++)
                if (!strcmp(word, banned[i]))
                        return true;
        return false;
}

void make_lower(char *s)
{
        for (int i = 0; s[i]; i++)
                s[i] = tolower(s[i]);
}

void free_root(struct tnode *root)
{
        if (!root)
                return;
        free_root(root->left);
        free_root(root->right);
        free(root->val);
        free(root);
}

static bool is_separ(char c)
{
        return strchr("!?',;. ", c) != NULL;
}

char *mostCommonWord(char *s, char **banned, int nbanned)
{
        int in_word = 0;
        char word[1001], *p;
        struct tnode *root = NULL;
        for (int i = 0; ; i++) {
                if (!in_word && !is_separ(s[i]) && s[i]) {
                        in_word = 1;
                        p = &s[i];
                } else if (in_word && (is_separ(s[i]) || !s[i])) {
                        in_word = 0;
                        memcpy(word, p, s + i - p);
                        word[s + i - p] = 0;
                        make_lower(word);
                        if (!is_banned(banned, nbanned, word))
                                root = bst_insert(root, word);
                }
                if (!s[i])
                        break;
        }
        struct tnode *most = most_common(root);
        char *res = strdup(most->val);
        free_root(root);
        return res;
}

