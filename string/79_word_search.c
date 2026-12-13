/* -------------------------- word exist in grid ---------------------------------- */

/* TODO: memory ok, but runtime bad */

#define MAX_ROWS        6
#define MAX_COLS        6
static bool visited[MAX_ROWS][MAX_COLS];
static char **grid;
static int grid_m, grid_n;
                
/* checks (i,j) and (k,l) */
static bool is_near(int i, int j, int k, int l)
{                       
        return (i == k && abs(j - l) == 1) || (j == l && abs(i - k) == 1);
}                               
                        
/* i, j is a (visited) starting position */
static bool do_exist(int i, int j, char *rest)
{
        if (!rest[0])
                return true;
        /* all neighbors not beyond board -- works only for small */
        for (int k = 0; k < grid_m; k++)
                for (int l = 0; l < grid_n; l++)
                        if (!visited[k][l] && is_near(i, j, k, l) &&
                                        rest[0] == grid[k][l]) {
                                visited[k][l] = 1;
                                if (do_exist(k, l, rest + 1))
                                        return true;
                                visited[k][l] = 0;      /* reset backtrack */
                        }
        return false;
}

bool exist(char **board, int m, int *cols, char *word)
{
        grid_n = cols[0];
        grid_m = m;
        /* visited must be reset at each launch!
         * given C array indexing, all must be initialized */
        memset(visited, 0, sizeof(visited));
        grid = board;
        for (int i = 0; i < grid_m; i++)
                for (int j = 0; j < grid_n; j++) {
                        if (grid[i][j] != word[0])
                                continue;
                        visited[i][j] = 1;
                        if (do_exist(i, j, word + 1))
                                return true;
                        visited[i][j] = 0; /* reset backtrack */
                }
        return false;
}

/* --------------------------------------------------------------- */

