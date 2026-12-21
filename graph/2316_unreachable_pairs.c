static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];
                i = id[i];
        }
        return i;
}

long long countPairs(int n, int **edges, int nedges, int *nedges_col)
{
        int *id = malloc(n * sizeof(int));
        int *sz = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
                id[i] = i;
                sz[i] = 1;
        }
        for (int i = 0; i < nedges; i++) {
                int r1 = find_root(id, edges[i][0]);
                int r2 = find_root(id, edges[i][1]);
                if (r1 == r2)
                        continue;
                if (sz[r1] < sz[r2]) {
                        id[r1] = r2;
                        sz[r2] += sz[r1];
                } else {
                        id[r2] = r1;
                        sz[r1] += sz[r2];
                }
        }
        /* multiplies obly by seen to avoid counting twice */
        long long pairs = 0, seen = 0;
        for (int i = 0; i < n; i++)
                if (id[i] == i) {
                        pairs += seen * sz[i];
                        seen += sz[i];
                }
        free(id);
        free(sz);
        return pairs;
}

