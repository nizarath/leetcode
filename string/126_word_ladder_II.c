/* ----------------------------- word ladder 2 ----------------------------------- */

/* firstly we build BFS (without visited[] unlike ladder 1, since there are multiple paths),
 * recording for each node its parents and recording depths to allow transitions only further,
 * and avoid looping backward
 *
 * then using DFS backtracking from end -> last and reversing, generate all paths
 */
 /* words are of same length */
static int wdiff(char *word1, char *word2)
{
        int d = 0;
        for (int i = 0; word1[i]; i++)
                if (word1[i] != word2[i])
                        d++;
        return d;
}

/* input: backtrack info, strings, filled output, recursiv. updated arr idx;
   word_idx also changes */
static void dfs(int word_idx, short *nparents, short *parents, int nwlist,
                char *b_word, char **wlist,
                char ***arr, int waylen,
                char **cur_path, int *cur_way, int cur_ind)
{
        if (word_idx == -1) {   /* another path is filled -- reset */
                cur_path[0] = b_word;
                for (int i = 0; i < waylen; i++)
                        arr[*cur_way][i] = strdup(cur_path[i]);
                (*cur_way)++;
                return;
        }
        cur_path[cur_ind] = wlist[word_idx];
        for (int i = 0; i < nparents[word_idx]; i++) {
                int par_idx = parents[word_idx * nwlist + i];
                dfs(par_idx, nparents, parents, nwlist,
                                b_word, wlist, arr, waylen, cur_path, cur_way, cur_ind - 1);
        }
}

char ***findLadders(char *b_word, char *e_word, char **wlist, int nwlist,
                        int *ret_size, int **ret_col_sizes)
{
        /* part 1 */
        /* for bfs */
        short *q = malloc((nwlist + 1) * sizeof(short));
        /* depth serves both for allocating columns in ret. array and avoiding
         * moving backwards */
        short *depth = calloc(nwlist, sizeof(short));
        /* for backtracking */
        short *nparents = calloc(nwlist, sizeof(short));
        short *parents = malloc(nwlist * nwlist * sizeof(short));
        /* number of ways is counted to allocate returned array */
        int *ways = calloc(nwlist, sizeof(int));
        int head = 0, tail = 0, last_index = -1;
        q[tail++] = -1;         /* means b_word */
        /* == avoids moving further end-node level in BFS */
        for (int level = 1; head < tail && last_index == -1; level++) {
                int level_size = tail - head;
                for (int i = 0; i < level_size; i++) {
                        short idx = q[head++];
                        char *cur_word;
                        if (idx == -1)
                                cur_word = b_word;
                        else {
                                cur_word = wlist[idx];
                                depth[idx] = level;
                        }
                        if (!strcmp(cur_word, e_word)) {
                                last_index = idx;
                                continue;
                        }
                        for (int j = 0; j < nwlist; j++) {
                                /* strcmp avoids looping through beg_word */
                                if (!(wdiff(cur_word, wlist[j]) == 1 &&
                                        strcmp(wlist[j], b_word) &&
                                        (depth[j] == 0 || depth[j]==level+1)))

                                        continue;
                                /* account for extra parent and new path */
                                parents[j * nwlist + nparents[j]++] = idx;
                                ways[j] += (idx == -1) ? 1 : ways[idx];
                                /* visit only if first time */
                                if (depth[j] == 0) {
                                        depth[j] = level + 1;
                                        q[tail++] = j;
                                }
                        }
                }
        }
        free(q);
        if (last_index == -1) {
                free(nparents);
                free(parents);
                free(depth);
                free(ways);
                *ret_size = 0;
                *ret_col_sizes = NULL;
                return NULL;
        }
	/* part 2 */
        int nways = ways[last_index];
        int waylen = depth[last_index];
        free(ways);
        free(depth);

        *ret_size = nways;
        *ret_col_sizes = malloc(nways * sizeof(int));
        char ***arr = malloc(nways * sizeof(char **));
        for (int i = 0; i < nways; i++) {
                arr[i] = malloc(waylen * sizeof(char *));
                (*ret_col_sizes)[i] = waylen;
        }
        char **cur_path = malloc(waylen * sizeof(char *));
        int cur_way = 0;
        dfs(last_index, nparents, parents, nwlist, b_word, wlist, arr,
                        waylen, cur_path, &cur_way, waylen - 1);
        free(cur_path);
        free(nparents);
        free(parents);
        return arr;
}

