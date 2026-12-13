struct tnode {
        bool final;
        struct tnode *links[26];
};

static struct tnode *mktnode(void)
{
        struct tnode *t = malloc(sizeof(struct tnode));
        t->final = false;
        memset(t->links, 0, sizeof(t->links));
        return t;
}

typedef struct {
        int cnt;
        struct tnode *root;     /* like a dummy node */
} WordDictionary;

WordDictionary *wordDictionaryCreate(void)
{
        WordDictionary *dict = malloc(sizeof(*dict));
        dict->cnt = 0;
        dict->root = mktnode();
        return dict;
}

void wordDictionaryAddWord(WordDictionary *dict, char *word)
{
        struct tnode *t = dict->root;
        for (int i = 0; word[i]; i++) {
                char idx = word[i] - 'a';
                if (!t->links[idx])
                        t->links[idx] = mktnode();
                t = t->links[idx];
        }
        t->final = true;
        dict->cnt++;
}

static bool do_search(struct tnode *root, char *word)
{
        char c = *word;
        if (!c)
                return root->final;
        if (c == '.') {
                for (int i = 0; i < 26; i++)
                        if (root->links[i] && do_search(root->links[i], word + 1))
                                return true;
                return false;
        }
        int idx = c - 'a';
        if (!root->links[idx])
                return false;
        return do_search(root->links[idx], word + 1);
}

bool wordDictionarySearch(WordDictionary *dict, char *word)
{
        return do_search(dict->root, word);
}

static void do_tfree(struct tnode *root)
{
        if (!root)
                return;
        for (int i = 0; i < 26; i++)
                do_tfree(root->links[i]);
        free(root);
}

void wordDictionaryFree(WordDictionary *dict)
{
        do_tfree(dict->root);
        free(dict);
}

