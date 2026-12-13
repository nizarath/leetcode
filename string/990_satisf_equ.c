static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];
                i = id[i];
        }
        return i;
}

bool equationsPossible(char **equs, int neq)
{
        int n = 26;
        int *id = malloc(n * sizeof(int));
        int *sz = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
                id[i] = i;
                sz[i] = 1;
        }
        for (int i = 0; i < neq; i++) {
                if (equs[i][1] == '!')
                        continue;
                int r1 = find_root(id, equs[i][0] - 'a');
                int r2 = find_root(id, equs[i][3] - 'a');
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
        for (int i = 0; i < neq; i++) {
                if (equs[i][1] != '!')
                        continue;
                int r1 = find_root(id, equs[i][0] - 'a');
                int r2 = find_root(id, equs[i][3] - 'a');
                if (r1 == r2) {
                        free(id);
                        free(sz);
                        return false;
                }
        }
        free(id);
        free(sz);
        return true;
}

