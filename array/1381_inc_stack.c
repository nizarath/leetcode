typedef struct {
        int *arr;
        int top;
        int max;
} CustomStack;

CustomStack *customStackCreate(int max)
{
        CustomStack *st = malloc(sizeof(*st));
        st->arr = malloc(max * sizeof(int));
        st->top = 0;
        st->max = max;
        return st;
}

void customStackPush(CustomStack *st, int x)
{
        if (st->top == st->max)
                return;
        st->arr[st->top++] = x;
}

int customStackPop(CustomStack *st)
{
        if (st->top == 0)
                return -1;
        else
                return st->arr[--st->top];
}

void customStackIncrement(CustomStack *st, int k, int val)
{
        if (k > st->top)
                k = st->top;
        for (int i = 0; i < k; i++)
                st->arr[i] += val;
}

void customStackFree(CustomStack *st)
{
        free(st->arr);
        free(st);
}

