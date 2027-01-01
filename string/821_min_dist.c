/* O(N^2) given the constraints;
 * the same dist variable tracks both directions
 */
int *shortestToChar(char *s, char c, int *nret)
{   
        *nret = strlen(s);
        int *res = malloc(*nret * sizeof(int));
        for (int i = 0; s[i]; i++)
                for (int dist = 0; ; dist++)
                        if ((i + dist < *nret && s[i + dist] == c) ||
                            (i - dist >= 0 && s[i - dist] == c)) {
                                res[i] = dist;
                                break;
                        }
        return res;
}
