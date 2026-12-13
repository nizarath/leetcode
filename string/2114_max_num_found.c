/* relies on the constraint: only 1 space between words, no lead/trail */
static int n_words(char *sentence)
{
        int n = 0;
        for (int i = 0; sentence[i]; i++)
                if (sentence[i] == ' ')
                        n++;
        return n + 1;
}

int mostWordsFound(char **sentences, int n)
{
        int max = 0;
        for (int i = 0; i < n; i++) {
                int nwords = n_words(sentences[i]);
                if (nwords > max)
                        max = nwords;
        }
        return max;
}

