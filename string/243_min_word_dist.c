/* TODO: O(N)/O(1) */
int shortestDistance(char **words, int nwords, char *word1, char *word2)
{
        int *idx1 = malloc(nwords * sizeof(int));
        int *idx2 = malloc(nwords * sizeof(int));
        int top1 = 0, top2 = 0;
        for (int i = 0; i < nwords; i++)
                if (!strcmp(words[i], word1))
                        idx1[top1++] = i;
                else if (!strcmp(words[i], word2))
                        idx2[top2++] = i;
        int min_dist = INT_MAX;
        for (int i = 0; i < top1; i++)
                for (int j = 0; j < top2; j++) { 
                        int diff = abs(idx1[i] - idx2[j]);
                        if (diff < min_dist)
                                min_dist = diff;
                }
        free(idx1);
        free(idx2);
        return min_dist;
}
