typedef struct {
	int *data;
	int head;
	int tail;
	int size;	/* to distinguish empty and full */
	int max_size;
} MyCircularQueue;

MyCircularQueue *myCircularQueueCreate(int k)
{
	MyCircularQueue *q = malloc(sizeof(*q));
	q->head = q->tail = 0;
	q->size = 0;
	q->data = malloc(k * sizeof(int));
	q->max_size = k;
	return q;
}

/* ret success */
bool myCircularQueueEnQueue(MyCircularQueue *q, int value)
{
	if (q->size == q->max_size)
		return false;
	q->data[q->tail] = value;
	q->tail = (q->tail + 1) % q->max_size;
	q->size++;
	return true;
}

/* ret success */
bool myCircularQueueDeQueue(MyCircularQueue *q)
{
	if (q->size == 0)
		return false;
	q->head = (q->head + 1) % q->max_size;
	q->size--;
	return true;
}

/* gets front or -1 */
int myCircularQueueFront(MyCircularQueue *q)
{
	if (q->size == 0)
		return -1;
	return q->data[q->head];
}


/* gets last or -1 */
int myCircularQueueRear(MyCircularQueue *q)
{
	if (q->size == 0)
		return -1;
	int ind = q->tail ? q->tail - 1 : q->max_size - 1;
	return q->data[ind];
}

bool myCircularQueueIsEmpty(MyCircularQueue *q)
{
	return q->size == 0;
}

bool myCircularQueueIsFull(MyCircularQueue *q)
{
	return q->size == q->max_size;
}

void myCircularQueueFree(MyCircularQueue *q)
{
	free(q->data);
	free(q);
}
