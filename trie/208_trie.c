/* replace with array indices for runtime improval */

struct tnode {
        bool final;
        struct tnode *links[26];
};

typedef struct {
        int cnt;
        struct tnode *root;     /* like a dummy node */
} Trie;

static struct tnode *mktnode(void)
{
        struct tnode *t = malloc(sizeof(struct tnode));
        t->final = false;
        memset(t->links, 0, sizeof(t->links));
        return t;
}

Trie *trieCreate(void)
{
        Trie *trie = malloc(sizeof(*trie));
        trie->cnt = 0;
        trie->root = mktnode();
        return trie;
}

void trieInsert(Trie *trie, char *word)
{
        struct tnode *t = trie->root;
        for (int i = 0; word[i]; i++) {
                char idx = word[i] - 'a';
                if (!t->links[idx])
                        t->links[idx] = mktnode();
                t = t->links[idx];
        }
        t->final = true;
        trie->cnt++;
}

bool trieSearch(Trie *trie, char *word)
{
        struct tnode *t = trie->root;
        for (int i = 0; word[i]; i++) {
                char idx = word[i] - 'a';
                if (!t->links[idx])
                        return false;
                t = t->links[idx];
        }
        return t->final;
}

bool trieStartsWith(Trie *trie, char *prefix)
{
        struct tnode *t = trie->root;
        for (int i = 0; prefix[i]; i++) {
                char idx = prefix[i] - 'a';
                if (!t->links[idx])
                        return false;
                t = t->links[idx];
        }
        return true;
}

static void do_tfree(struct tnode *root)
{
        if (!root)
                return;
        for (int i = 0; i < 26; i++)
                do_tfree(root->links[i]);
        free(root);
}

void trieFree(Trie *trie)
{
        do_tfree(trie->root);
        free(trie);
}
