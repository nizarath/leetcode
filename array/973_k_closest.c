struct point {
        int x;
        int y;
        int d;
};

static int point_cmp(const void *p1, const void *p2)
{
        int d1 = ((struct point *)p1)->d;
        int d2 = ((struct point *)p2)->d;
        return (d1 > d2) - (d1 < d2);
}

int **kClosest(int **points, int n, int *_stuff, int k, int *ret_size,
                int **ret_cols)
{
        /* prepare output */
        *ret_size = k;
        int **res = malloc(k * sizeof(int *));
        *ret_cols = malloc(k * sizeof(int));
        for (int i = 0; i < k; i++) {
                (*ret_cols)[i] = 2;
                res[i] = malloc(sizeof(int) * 2);
        }

        /* logic */
        struct point *arr = malloc(n * sizeof(struct point));
        for (int i = 0; i < n; i++) {
                int x = points[i][0];
                int y = points[i][1];
                arr[i].x = x;
                arr[i].y = y;
                arr[i].d = x*x + y*y;
        }
        qsort(arr, n, sizeof(*arr), point_cmp);
        for (int i = 0; i < k; i++) {
                res[i][0] = arr[i].x;
                res[i][1] = arr[i].y;
        }
        free(arr);
        return res;
}

