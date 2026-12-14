struct ret {
        int cnt;
        int sum;
};

static struct ret do_delete(int node, int **children, int *nchild, int *vals)
{
        struct ret ret = { 1, vals[node] };
        for (int i = 0; i < nchild[node]; i++) {
                struct ret child_ret = do_delete(children[node][i], children, nchild, vals);
                ret.cnt += child_ret.cnt;
                ret.sum += child_ret.sum;
        }
        if (ret.sum == 0)
                ret.cnt = 0;
        return ret;
}

int deleteTreeNodes(int n, int *pars, int npars, int *vals, int nvals)
{
        /* determine root and set children */
        int **children = calloc(n, sizeof(int *));
        int *nchild = calloc(n, sizeof(int));
        int root = 0;
        for (int i = 0; i < n; i++)
                if (pars[i] == -1)
                        root = i;
                else
                        nchild[pars[i]]++;
        for (int i = 0; i < n; i++)
                if (nchild[i] > 0)
                        children[i] = malloc(nchild[i] * sizeof(int));
        /* setting children in O(n) */
        int *tops = calloc(n, sizeof(int));
        for (int i = 0; i < n; i++) {
                int par = pars[i];
                if (par != -1)
                        children[par][tops[par]++] = i;
        }
        free(tops);

        /* logic */
        struct ret ret = do_delete(root, children, nchild, vals);

        /* freeing */
        for (int i = 0; i < n; i++)
                if (children[i])
                        free(children[i]);
        free(children);
        free(nchild);
        return ret.cnt;
}

