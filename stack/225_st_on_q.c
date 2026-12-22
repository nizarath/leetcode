/* stack is according to leetcode constraints */
/* -------------------- queue ------------------ */
struct queue {
        int arr[100];
        int head;
        int tail;
        int size;
};

static struct queue *q_create(void)
{
        struct queue *q = malloc(sizeof(*q));
        q->head = 0;
        q->tail = 0;
        q->size = 0;
        return q;
}

static bool q_is_empty(struct queue *q)
{
        return q->size == 0;
}

static int q_size(struct queue *q)
{
        return q->size;
}

static int q_peek(struct queue *q)
{
        if (q->size == 0)
                return -1;
        return q->arr[q->head];
}

static int q_get(struct queue *q)
{
        if (q->size == 0)
                return -1;
        int val = q->arr[q->head];
        q->head = (q->head + 1) % 100;
        q->size--;
        return val;
}

static int q_put(struct queue *q, int val)
{
        if (q->size == 100)
                return -1;
        q->arr[q->tail] = val;
        q->tail = (q->tail + 1) % 100;
        q->size++;
        return val;
}

static void q_free(struct queue *q)
{
        free(q);
}

/* -------------- stack --------------- */

typedef struct {
        struct queue *q;
} MyStack;

MyStack *myStackCreate(void)
{
        MyStack *st = malloc(sizeof(*st));
        st->q = q_create();
        return st;
}

void myStackPush(MyStack *st, int x)
{
        struct queue *q = st->q;
        int size = q_size(q);
        q_put(q, x);
        for (; size; size--) {
                int val = q_get(q);
                q_put(q, val);
        }
}

int myStackPop(MyStack *st)
{
        return q_get(st->q);
}

int myStackTop(MyStack *st)
{
        int val = q_peek(st->q);
        return val;
}

bool myStackEmpty(MyStack *st)
{
        return q_is_empty(st->q);
}

void myStackFree(MyStack *st)
{
        q_free(st->q);
        free(st);
}

