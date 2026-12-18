/* any two vertices must be connected by exactly one path:
 * the wrong solution is to count edges as n - 1, 
 * and ensure that each 0..n-1 vertex is in some edge, it fails at
 * a------b      c
 *             /__\
 */
static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];
                i = id[i];
        }
        return i;
}

bool validTree(int n, int **edges, int nedges, int *nedges_col)
{
        if (n != nedges + 1)
                return false;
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
                        free(id);
                        free(sz);
                        return false;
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
        return true;
}

