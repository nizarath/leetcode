/* there is no need to build struct stack DS */
/* loop over target, rather than n, avoids need for "finished" check */
char **buildArray(int *target, int target_size, int n, int *n_ret)
{
        /* number of operations in result <= 2*last (each push/pop) - targetsize 
         * (remove extra pops) */
        int last = target[target_size - 1];
        int max_ops = 2 * last - target_size;
        char **res = malloc(max_ops * sizeof(char *));
        int top = 0, cur = 1;
        for (int i = 0; i < target_size; i++) {
                while (cur < target[i]) {
                        res[top++] = "Push";
                        res[top++] = "Pop";
                        cur++;
                }
                res[top++] = "Push";
                cur++;
        }
        *n_ret = top;
        return res;
}

