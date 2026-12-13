char *mergeAlternately(char *word1, char *word2)
{       
        int l1 = strlen(word1), l2 = strlen(word2);
        char *res = malloc(l1 + l2 + 1);
        int top = 0;
        char *p1 = word1, *p2 = word2;
        for (; *p1 && *p2; p1++, p2++) {
                res[top++] = *p1;
                res[top++] = *p2;
        }
        for (; *p1; p1++)
                res[top++] = *p1;
        for (; *p2; p2++)
                res[top++] = *p2;
        res[top] = 0;
        return res;
}

