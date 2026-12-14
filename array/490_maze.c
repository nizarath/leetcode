static void roll(int x0, int y0, int dx, int dy, int *x2, int *y2,
                int **maze, int m, int n)
{
        int x = x0, y = y0;
        while (x >= 0 && x < m && y >= 0 && y < n && maze[x][y] == 0) {
                x += dx;
                y += dy;
        }
        *x2 = x - dx;
        *y2 = y - dy;
}

static bool dfs(int x, int y, int goal_x, int goal_y, 
                int **maze, int m, int n, bool **visited)
{
        if (x == goal_x && y == goal_y)
                return true;
        if (visited[x][y])
                return false;
        visited[x][y] = true;
        int x2, y2;
        roll(x, y, 1, 0, &x2, &y2, maze, m, n);
        if (dfs(x2, y2, goal_x, goal_y, maze, m, n, visited))
                return true;
        roll(x, y, -1, 0, &x2, &y2, maze, m, n);
        if (dfs(x2, y2, goal_x, goal_y, maze, m, n, visited))
                return true;
        roll(x, y, 0, 1, &x2, &y2, maze, m, n);
        if (dfs(x2, y2, goal_x, goal_y, maze, m, n, visited))
                return true;
        roll(x, y, 0, -1, &x2, &y2, maze, m, n);
        if (dfs(x2, y2, goal_x, goal_y, maze, m, n, visited))
                return true;
        return false;
}

bool hasPath(int **maze, int m, int *ncol, int *start, int nstart,
                int *dest, int ndest)
{
        int n = *ncol; 
        bool **visited = malloc(m * sizeof(bool *));
        for (int i = 0; i < m; i++)
                visited[i] = calloc(n, sizeof(bool));
        bool res = dfs(start[0], start[1], dest[0], dest[1],
                        maze, m, n, visited);
        for (int i = 0; i < m; i++)
                free(visited[i]);
        free(visited);
        return res;
}

