/* TODO: without strcmp */
char *largestMerge(char *word1, char *word2)
{
        int l1 = strlen(word1), l2 = strlen(word2);
        char *s = malloc(l1 + l2 + 1);
        int i1 = 0, i2 = 0, i = 0;
        while (i1 < l1 && i2 < l2) 
                if (strcmp(word1 + i1, word2 + i2) >= 0)
                        s[i++] = word1[i1++];
                else
                        s[i++] = word2[i2++];
        while (i1 < l1)
                s[i++] = word1[i1++];
        while (i2 < l2)
                s[i++] = word2[i2++];
        s[i] = 0;
        return s;
}
