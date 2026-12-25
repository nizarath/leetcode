/* -------------------------------------- sort characters by frequency -------------------------------- */
struct freq_el {
        char c;
        int freq;
};

/* leetcode asks for decreasing order */
int freq_cmp(const void *el1, const void *el2)
{
        return ((struct freq_el *)el2)->freq - ((struct freq_el *)el1)->freq;
}

static void init_freq(struct freq_el *freq)
{
        for (int i = 0; i < 26; i++) {
                freq[i].c = 'a' + i;
                freq[i].freq = 0;
        }
        for (int i = 26; i < 52; i++) {
                freq[i].c = 'A' + i - 26;
                freq[i].freq = 0;
        }
        for (int i = 52; i < 62; i++) {
                freq[i].c = '0' + i - 52;
                freq[i].freq = 0;
        }
}

char *frequencySort(char *s)
{
        struct freq_el freq[62];
        init_freq(freq);
        int len = 0;
        for (int i = 0; s[i]; i++) {
                if (islower(s[i]))
                        freq[s[i] - 'a'].freq++;
                else if (isupper(s[i]))
                        freq[s[i] - 'A' + 26].freq++;
                else
                        freq[s[i] - '0' + 52].freq++;
                len++;
        }
        qsort(freq, 62, sizeof(struct freq_el), freq_cmp);
        /* fill the result */
        char *res = malloc(len + 1);
        int top = 0;
        for (int i = 0; i < 62; i++)
                for (int j = 0; j < freq[i].freq; j++)
                        res[top++] = freq[i].c;
        res[top] = 0;
        return res;
}
/* -------------------------------------------------------------------------------------------------------- */

