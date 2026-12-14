typedef struct {
        int *arr;
        int top;
        int size;
} Vector2D;

Vector2D *vector2DCreate(int **vec, int n, int *n_col)
{
        int total = 0;
        for (int i = 0; i < n; i++)
                total += n_col[i];
        Vector2D *v = malloc(sizeof(*v));
        v->arr = malloc(total * sizeof(int));
        v->size = total;
        v->top = 0;
        for (int i = 0; i < n; i++)
                for (int j = 0; j < n_col[i]; j++)
                        v->arr[v->top++] = vec[i][j];
        v->top = 0;
        return v;
}

int vector2DNext(Vector2D *v)
{
        return v->arr[v->top++];
}

bool vector2DHasNext(Vector2D *v)
{
        return v->top < v->size;
}

void vector2DFree(Vector2D *v)
{
        free(v->arr);
        free(v);
}

