static void do_paths(int v, int target, int **res, int *npath, int *path, int top,
                int **graph, int *adj, int *nret_col)
{
        path[top++] = v; 
        if (v == target) {
                res[*npath] = malloc(top * sizeof(int));
                for (int i = 0; i < top; i++)
                        res[*npath][i] = path[i];
                nret_col[*npath] = top;
                (*npath)++;
                return;
        }
        for (int i = 0; i < adj[v]; i++) {
                int neighbor = graph[v][i];
                do_paths(neighbor, target, res, npath, path, top, graph, adj, nret_col);
        }
}

int **allPathsSourceTarget(int **graph, int n, int *adj,
                                int *nret, int **nret_col)
{
        /* at max -- all subsets of n-2 intermediate nodes */
        int max_npath = 1 << (n - 2);
        int **res = malloc(max_npath * sizeof(int *));
        *nret_col = malloc(max_npath * sizeof(int));
        int npath = 0;
        int *path = malloc(n * sizeof(int));
        do_paths(0, n-1, res, &npath, path, 0, graph, adj, *nret_col);
        free(path); 
        *nret = npath;
        return res;
}

