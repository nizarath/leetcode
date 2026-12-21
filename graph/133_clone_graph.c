/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     int numNeighbors;
 *     struct Node **neighbors;
 * };
 */

static struct Node *do_clone(struct Node *orig,
                                struct Node **cloned_visited)
{
        if (!orig)
                return NULL;
        if (cloned_visited[orig->val])
                return cloned_visited[orig->val];
        struct Node *cloned = malloc(sizeof(*cloned));
        cloned->val = orig->val;
        cloned->numNeighbors = orig->numNeighbors;
        cloned_visited[cloned->val] = cloned;
        if (cloned->numNeighbors > 0)
                cloned->neighbors = malloc(cloned->numNeighbors *
                                        sizeof(struct Node *));
        else
                cloned->neighbors = NULL;
        for (int i = 0; i < cloned->numNeighbors; i++)
                cloned->neighbors[i] = do_clone(orig->neighbors[i],
                                cloned_visited);
        return cloned;
}

struct Node *cloneGraph(struct Node *orig)
{
        struct Node *cloned_visited[101] = { NULL };
        return do_clone(orig, cloned_visited);
}

