/* -------------------- delete for two strings ---------------- */

struct state {
        short i;
        short j;
        short steps;
};

/* uses BFS with state = (remaining w1, remaining w2) with reducing 
 * either by 1. However to avoid undoing changes to w1, w2 it stores not them,
 * but their lengths: (l1, l2). 
 * This works even when middle chars must be removed, because it cuts
 * equal suffixes on each step without considering this a step.
 */
int minDistance(char *w1, char *w2)
{
        int l1 = strlen(w1), l2 = strlen(w2);
        char visited[501][501] = { 0 };
        struct state q[501 * 501];
        int head = 0, tail = 0;
        struct state init = { l1, l2, 0 };
        q[tail++] = init;
        while (head < tail) {
                struct state s = q[head++];
                int i = s.i;
                int j = s.j;
                int steps = s.steps;
                /* cut suffixes at same step */
                while (i > 0 && j > 0 && w1[i-1] == w2[j-1]) {
                        i--;
                        j--;
                }
                if (i + j == 0) /* both are 0 */
                        return steps;
                if (i > 0 && !visited[i-1][j]) {
                        visited[i-1][j] = 1;
                        struct state next = { i - 1, j, steps + 1 };
                        q[tail++] = next;
                }
                if (j > 0 && !visited[i][j-1]) {
                        visited[i][j-1] = 1;
                        struct state next = { i, j-1, steps + 1 };
                        q[tail++] = next;
                }
        }
        /* cannot reach here */
        return -1;
}

