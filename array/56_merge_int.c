/* ------------------------------ merge intervals --------------------------- */
/* treat all [a, d], [b, c] as [a+, d-, b+, c-] and sort into [a+, b+, c-, d-]
 * where + is analogous to ( and - to ), and after counter from state "inside"
 * reaches 0, add another pair to output
 *
 * the only issue is to merge [a+, b-, b+, c-] into [a, c] and not [a, b][b,c]
 * which can be ensured by reordering b-b+ to b+b- and using same logic
 * as described above
 */
struct event {
        int pos;
        int type; /* +1 = open, -1 = close, this values are preferred to
        arbitrary open > close in order to add them as + in - in the loop,
        not only in sorter */
};

static int ev_cmp(const void *a, const void *b)
{
        const struct event *ea = a;
        const struct event *eb = b;
        if (ea->pos != eb->pos)
                return (ea->pos > eb->pos) - (ea->pos < eb->pos);
        /* tie-breaker */
        return (eb->type > ea->type) - (eb->type < ea->type);
}

int **merge(int **intervals, int n, int *col_sizes, int *n_ret,
                int **ret_col_sizes)
{
        struct event *ev = malloc(2 * n * sizeof(*ev));
        for (int i = 0; i < n; i++) {
                ev[2 * i] = (struct event){ intervals[i][0], +1 };
                ev[2 * i + 1] = (struct event){ intervals[i][1], -1 };
        }
        qsort(ev, 2*n, sizeof(*ev), ev_cmp);

        int **res = malloc(n * sizeof(int *));
        *ret_col_sizes = malloc(n * sizeof(int));
        int top = 0, depth = 0, start = 0;
        for (int i = 0; i < 2*n; i++) {
                if (depth == 0)
                        start = ev[i].pos;
                depth += ev[i].type;
                if (depth == 0) {
                        res[top] = malloc(2 * sizeof(int));
                        res[top][0] = start;
                        res[top][1] = ev[i].pos;
                        (*ret_col_sizes)[top] = 2;
                        top++;
                }
        }
        free(ev);
        *n_ret = top;
        return res;
}

