static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];
                i = id[i];
        }
        return i;
}

int *findRedundantConnection(int **edges, int nedges, int *nedges_col,
                int *nret)
{
        int n = nedges + 1;
        int *id = malloc(n * sizeof(int));
        int *sz = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
                id[i] = i;
                sz[i] = 1;
        }
        for (int i = 0; i < nedges; i++) {
                int r1 = find_root(id, edges[i][0]);
                int r2 = find_root(id, edges[i][1]);
                if (r1 == r2) {
                        int *res = malloc(2 * sizeof(int));
                        res[0] = edges[i][0];
                        res[1] = edges[i][1];
                        *nret = 2;
                        free(id);
                        free(sz);
                        return res;
                }
                if (sz[r1] < sz[r2]) {
                        id[r1] = r2;
                        sz[r2] += sz[r1];
                } else {
                        id[r2] = r1;
                        sz[r1] += sz[r2];
                }
        }
        free(id);
        free(sz);
        *nret = 0;
        return NULL;
}

