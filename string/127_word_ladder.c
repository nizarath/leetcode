/* ------------------------ word ladder --------------------------- */
                        
/* DFS is wrong algorith here -- with global visited array it will return
 * wrong long path found before the shorter one, and with resetting visited,
 * becomes O(N!)
 * BFS solves both issues (array remains global and runtime is O(n^2 * len)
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

/* the task is basically shortest path in unweighted graph */
int ladderLength(char *b_word, char *e_word, char **wlist, int nwlist)
{
        char *visited = calloc(nwlist, 1);
        int *q = malloc((nwlist + 1) * sizeof(int));
        int head = 0, tail = 0;
        q[tail++] = -1;         /* means b_word */
        for (int level = 1; head < tail; level++) {
                int level_size = tail - head;
                for (int i = 0; i < level_size; i++) {
                        int idx = q[head++];
                        char *cur_word = idx == -1 ? b_word : wlist[idx];
                        if (!strcmp(cur_word, e_word)) {
                                free(q);
                                free(visited);
                                return level;
                        }
                        for (int j = 0; j < nwlist; j++)
                                if (!visited[j] && wdiff(cur_word, wlist[j]) == 1) {
                                        visited[j] = 1;
                                        q[tail++] = j;
                                }
                }
        }
        free(q);
        free(visited);
        return 0;
}

