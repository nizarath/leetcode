double averageWaitingTime(int **req, int n, int *n_col)
{
        double t = 0;
        int done_at = 0;
        for (int i = 0; i < n; i++) {
                if (req[i][0] >= done_at) {
                        t += req[i][1];
                        done_at = req[i][0] + req[i][1];
                } else {
                        done_at += req[i][1];
                        t += done_at - req[i][0];
                }
        }
        return t / n;
}

