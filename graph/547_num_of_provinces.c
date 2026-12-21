static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];
                i = id[i];
        }
        return i;
}

int findCircleNum(int **mat, int n, int *n_col)
{
        int *id = malloc(n * sizeof(int));
        int *sz = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
                id[i] = i;
                sz[i] = 1;
        }
        for (int i = 0; i < n - 1; i++)
                for (int j = i + 1; j < n; j++) {
                    if (mat[i][j] == 0)
                        continue;
                    int r1 = find_root(id, i);
                    int r2 = find_root(id, j);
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
        int ncomp = 0;
        for (int i = 0; i < n; i++)
                if (id[i] == i)
                        ncomp++;
        free(id);
        free(sz);
        return ncomp;
}
