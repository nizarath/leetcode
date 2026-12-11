typedef struct {
	int *data;
	int head;
	int tail;
	int size;	/* to distinguish empty and full */
	int max_size;
} MyCircularDeque;

MyCircularDeque *myCircularDequeCreate(int k)
{
	MyCircularDeque *q = malloc(sizeof(*q));
	q->head = q->tail = 0;
	q->size = 0;
	q->data = malloc(k * sizeof(int));
	q->max_size = k;
	return q;
}

/* ret success */
bool myCircularDequeInsertFront(MyCircularDeque *q, int val)
{
	if (q->size == q->max_size)
		return false;
	q->head = q->head ? q->head - 1 : q->max_size - 1;
	q->data[q->head] = val;
	q->size++;
	return true;
}

/* ret success */
bool myCircularDequeInsertLast(MyCircularDeque *q, int val)
{
	if (q->size == q->max_size)
		return false;
	q->data[q->tail] = val;
	q->tail = (q->tail + 1) % q->max_size;
	q->size++;
	return true;
}

bool myCircularDequeDeleteFront(MyCircularDeque *q)
{
	if (q->size == 0)
		return false;
	q->head = (q->head + 1) % q->max_size;
	q->size--;
	return true;
}

bool myCircularDequeDeleteLast(MyCircularDeque *q)
{
	if (q->size == 0)
		return false;
	q->tail = q->tail ? q->tail - 1 : q->max_size - 1;
	q->size--;
	return true;
}

int myCircularDequeGetFront(MyCircularDeque *q)
{
	if (q->size == 0)
		return -1;
	return q->data[q->head];
}

int myCircularDequeGetRear(MyCircularDeque *q)
{
	if (q->size == 0)
		return -1;
	int ind = q->tail ? q->tail - 1 : q->max_size - 1;
	return q->data[ind];
}


bool myCircularDequeIsEmpty(MyCircularDeque *q)
{
	return q->size == 0;
}

bool myCircularDequeIsFull(MyCircularDeque *q)
{
	return q->size == q->max_size;
}

void myCircularDequeFree(MyCircularDeque *q)
{
	free(q->data);
	free(q);
}
