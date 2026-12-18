Union-find is a very interesting algorithm described in introductory chapter of
Sedgewick "Algorithms in C", vol. I.
It is based on each element storing link to "upper" one until root storing 
itself.
Initially all elements are independent roots. While input connections a-b 
appear,
the roots are found, and then task-specific processing -- for example
roots are same already, meaning new connection is redundant (task 684) or
the graph (whose edges are input) is not a tree (task 261). When roots are
different to establish the connection one of them is repointed to another.
After all input connections are processed, the id array of roots can be looped
to find number of connected components (tasks 547, 323) or checking if path
between two given nodes exist (task 1971).

The connectivity "trees" built that way depend on the order of input. 
However for any input they can be made relatively small
by two improving ideas described in Sedgewick:
- path flattening on each root find (so that later tree becomes N-ary tree 
with small height and very large N), and 
- keeping current tree heights so that when merging it is the lowest tree 
root which becomes another child of highest tree (which does not change tree 
height, while the opposite would increase it by 1).

This pattern, extendable depending on the task, is for example like this:

static int find_root(int *id, int i)
{
        while (i != id[i]) {
                id[i] = id[id[i]];	/* flattening */
                i = id[i];
        }
        return i;
}

ret_type leet_code_task(int n, int **edges, int nedges, int *nedges_col)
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
                if (r1 == r2) {
			/* depends on specific task */
                } else {
			/* depends on specific tasks */
		}
		/* weighting */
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
	/* depends on specific tasks */
}

