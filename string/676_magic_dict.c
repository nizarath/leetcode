typedef struct {
        char **words;
        int n;
} MagicDictionary;

MagicDictionary *magicDictionaryCreate(void)
{
        MagicDictionary *d = malloc(sizeof(*d));
        return d;
}

void magicDictionaryBuildDict(MagicDictionary *d, char **words, int n)
{
        d->words = malloc(n * sizeof(char *));
        d->n = n;
        for (int i = 0; i < n; i++)
                d->words[i] = strdup(words[i]);
}

bool magicDictionarySearch(MagicDictionary *d, char *word)
{
        int len = strlen(word);
        for (int i = 0; i < d->n; i++) {
                if (len != strlen(d->words[i]))
                        continue;
                int diff = 0;
                for (int j = 0; j < len; j++)
                        if (d->words[i][j] != word[j] && ++diff > 1)
                                break;
                if (diff == 1)
                        return true;
        }
        return false;
}

void magicDictionaryFree(MagicDictionary *d)
{
        for (int i = 0; i < d->n; i++)
                free(d->words[i]);
        free(d->words);
        free(d);
}
