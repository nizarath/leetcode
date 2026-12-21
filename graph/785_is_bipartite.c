/* the idea is that each edge connects vertices of opposite colors
 * (not taking into account number of connected components in graph),
 * called blue/red below, and the algorithm paints unvisited vertices
 * of current node into opposite color, and fails finding neighbor 
 * already painted into same color.
 *
 * for k disconnected components, each component is either blue/red,
 * giving 2^(k-1) distinct bipartitions, but they do not conflict with 
 * each other and algorithm is guaranteed to fall into one of them
 */
/* 0 means not colored, -1 is blue/red, 1 is opposite */
static bool do_bipart(int v, int color, int *colors, int **graph, int *n_adj)
{
        colors[v] = color;
        for (int i = 0; i < n_adj[v]; i++) {
                int neighbor = graph[v][i];
                if (colors[neighbor] == color)
                        return false;
                if (colors[neighbor] == 0 && !do_bipart(neighbor,
                                        -color, colors, graph, n_adj))
                        return false;
        }
        return true;
}

bool isBipartite(int **graph, int n, int *n_adj)
{
        int *colors = calloc(n, sizeof(int));
        for (int i = 0; i < n; i++)
                if (colors[i] == 0 && !do_bipart(i, 1, colors, graph, n_adj)) {
                        free(colors);
                        return false;
                }
        free(colors);
        return true;
}

