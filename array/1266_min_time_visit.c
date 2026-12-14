int minTimeToVisitAllPoints(int **points, int npoints, int *npoints_cols)
{
        int time = 0;
        for (int i = 0; i < npoints - 1; i++) {
                int dx = abs(points[i+1][0] - points[i][0]);
                int dy = abs(points[i+1][1] - points[i][1]);
                time += dx > dy ? dx : dy;
        }
        return time;
}

