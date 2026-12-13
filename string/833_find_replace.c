/* the idea, since indices are not sorted, is firstly to mark indices where 
 * replacement must happen, and then walk over them appending the result
 */
/* all n_ are same */
char *findReplaceString(char *s, int *indices, int n_indices, char **sources,
                        int n_sources, char **targets, int n_targets)
{
        int len = strlen(s);
        int match[len];
        memset(match, -1, len * sizeof(int));
        for (int i = 0; i < n_indices; i++)
                if (!strncmp(s + indices[i], sources[i], strlen(sources[i])))
                        match[indices[i]] = i;
        char *res = malloc(56*1024);
        int top = 0;
        for (int i = 0; i < len; )
                if (match[i] != -1) {
                        int l = strlen(targets[match[i]]);
                        memcpy(res + top, targets[match[i]], l);
                        top += l;
                        i += strlen(sources[match[i]]);
                } else {
                        res[top++] = s[i];
                        i++;
                }
        res[top] = 0;
        return res;
}

