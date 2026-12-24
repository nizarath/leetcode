/* ----------------------- map with prefixes ------------------ */

struct tnode {
        int val;        /* 0 = not final */
        struct tnode *links[26];
};

static struct tnode *mktnode(void)
{
        struct tnode *t = malloc(sizeof(*t));
        t->val = 0;
        memset(t->links, 0, sizeof(t->links));
        return t;
}

typedef struct {
        struct tnode *root;
} MapSum;

MapSum *mapSumCreate(void)
{
        MapSum *map = malloc(sizeof(*map));
        map->root = mktnode();
        return map;
}

void mapSumInsert(MapSum *map, char *key, int val)
{
        struct tnode *t = map->root;
        for (int i = 0; key[i]; i++) {
                char idx = key[i] - 'a';
                if (!t->links[idx])
                        t->links[idx] = mktnode();
                t = t->links[idx];
        }
        t->val = val;
}

static int do_map_sum(struct tnode *t)
{
        if (!t)
                return 0;
        int sum = t->val;
        for (int i = 0; i < 26; i++)
                sum += do_map_sum(t->links[i]);
        return sum;
}

int mapSumSum(MapSum *map, char *prefix)
{
        struct tnode *t = map->root;
        for (int i = 0; prefix[i]; i++) {
                char idx = prefix[i] - 'a';
                if (!t->links[idx])
                        return 0;
                t = t->links[idx];
        }
        return do_map_sum(t);
}

static void do_tfree(struct tnode *root)
{
        if (!root)
                return;
        for (int i = 0; i < 26; i++)
                do_tfree(root->links[i]);
        free(root);
}

void mapSumFree(MapSum *map)
{
        do_tfree(map->root);
        free(map);
}

