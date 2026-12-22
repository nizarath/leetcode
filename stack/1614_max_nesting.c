/* here simple counter (like in validators) doesn't work,
 * must gather lpar and rpar
 */
int maxDepth(char *s)
{
        int lpar = 0, rpar = 0;
        int max = 0;
        for (int i = 0; s[i]; i++)
                if (s[i] == '(') {
                        lpar++;
                        if (lpar - rpar > max)
                                max = lpar - rpar;
                } else if (s[i] == ')')
                        rpar++;
        return max;
}

