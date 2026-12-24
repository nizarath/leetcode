/* ----------- dictionary searching by prefix and suffix ---------- */
struct tnode {
        int idx;
        struct tnode *links[27];        /* { as separator after suffix */
};

static struct tnode *mktnode(void)
{
        struct tnode *t = malloc(sizeof(*t));
        memset(t->links, 0, sizeof(t->links));
        return t;
}

typedef struct {
        struct tnode *root;
        int top;
} WordFilter;

/* the minus is that there will be many duplicates of full
 * words
 */
static void insert_word(WordFilter *wf, char *word, int word_idx)
{
        struct tnode *t = wf->root;
        for (int i = 0; word[i]; i++) {
                char idx = word[i] - 'a';
                if (!t->links[idx])
                        t->links[idx] = mktnode();
                t = t->links[idx];
                t->idx = word_idx;
        }
}

/* better start insertion from full words */
WordFilter *wordFilterCreate(char **words, int nwords)
{
        WordFilter *wf = malloc(sizeof(*wf));
        wf->root = mktnode();
        wf->top = 0;
        char buf[20];
        int idx = 0;
        for (int i = 0; i < nwords; i++, idx++) {
                char *w = words[i];
                int len = strlen(w);
                for (int j = 0; j <= len; j++) {
                        strcpy(buf, w + j);
                        buf[len - j] = '{';
                        strcpy(buf + len - j + 1, w);
                        insert_word(wf, buf, idx);
                }
        }
        return wf;
}

int wordFilterF(WordFilter *wf, char *pref, char *suff)
{
        struct tnode *t = wf->root;
        for (int i = 0; suff[i]; i++) {
                char idx = suff[i] - 'a';
                if (!t->links[idx])
                        return -1;
                t = t->links[idx];
        }
        if (!t->links[26])
                return -1;
        t = t->links[26];
        for (int i = 0; pref[i]; i++) {
                char idx = pref[i] - 'a';
                if (!t->links[idx])
                        return -1;
                t = t->links[idx];
        }
        return t->idx;
}

static void do_tfree(struct tnode *root)
{
        if (!root)
                return;
        for (int i = 0; i < 27; i++)
                do_tfree(root->links[i]);
        free(root);
}

void wordFilterFree(WordFilter *wf)
{
        do_tfree(wf->root);
        free(wf);
}

