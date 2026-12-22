/* -------------------------- stack --------------------------- */
struct stack {
        int arr[100];
        int top;
};

static struct stack *st_create(void)
{
        struct stack *st = malloc(sizeof(*st));
        st->top = 0;
        return st;
}

static void st_push(struct stack *st, int val)
{
        if (st->top == 100)
                return;
        st->arr[st->top++] = val;
}

static int st_pop(struct stack *st)
{
        if (st->top == 0)
                return -1;
        return st->arr[--st->top];
}

static int st_peek(struct stack *st)
{
        if (st->top == 0)
                return -1;
        return st->arr[st->top - 1];
}

static bool st_is_empty(struct stack *st)
{
        return st->top == 0;
}

static int st_size(struct stack *st)
{
        return st->top;
}

static void st_free(struct stack *st)
{
        free(st);
}

/* ------------------------- queue -------------------------- */
/* see task constraints */

typedef struct {
        struct stack *in_st;
        struct stack *out_st;
} MyQueue;

MyQueue *myQueueCreate(void)
{
        MyQueue *q = malloc(sizeof(*q));
        q->in_st = st_create();
        q->out_st = st_create();
        return q;
}

void myQueuePush(MyQueue *q, int x)
{
        st_push(q->in_st, x);
}

int myQueuePeek(MyQueue *q)
{
        if (st_is_empty(q->out_st))
                while (!st_is_empty(q->in_st))
                        st_push(q->out_st, st_pop(q->in_st));
        return st_peek(q->out_st);
}

int myQueuePop(MyQueue *q)
{
        myQueuePeek(q);
        return st_pop(q->out_st);
}

bool myQueueEmpty(MyQueue *q)
{
        return st_is_empty(q->in_st) && st_is_empty(q->out_st);
}

void myQueueFree(MyQueue *q)
{
        free(q->in_st);
        free(q->out_st);
        free(q);
}
