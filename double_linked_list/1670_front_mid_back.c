/* for O(1) middle operations with array design two halves must be stored 
 */
#define N       1000

typedef struct {
	int data[N];    /* alloc full not to worry about overlaps */
	int front, back;
	int size;
} FrontMiddleBackQueue;

FrontMiddleBackQueue *frontMiddleBackQueueCreate(void)
{
	FrontMiddleBackQueue *q = malloc(sizeof(*q));
	q->front = 0;
	q->back = 0;
	q->size = 0;
	return q;
}

void frontMiddleBackQueuePushFront(FrontMiddleBackQueue *q, int val)
{
	q->front = (q->front ? q->front - 1 : N - 1);
	q->data[q->front] = val;
	q->size++;
}

/* mid = (front + back) / 2 and memmove do not work because of wrap */
void frontMiddleBackQueuePushMiddle(FrontMiddleBackQueue *q, int val)
{
	int mid = (q->front + q->size / 2) % N, prev;
	for (int i = q->back; i != mid; i = prev) {
		prev = (i ? i - 1 : N - 1);
		q->data[i] = q->data[prev];
	}
	q->data[mid] = val;
	q->back = (q->back + 1) % N;
	q->size++;
}

void frontMiddleBackQueuePushBack(FrontMiddleBackQueue *q, int val)
{
	q->data[q->back] = val;
	q->back = (q->back + 1) % N;
	q->size++;
}

int frontMiddleBackQueuePopFront(FrontMiddleBackQueue *q)
{
	if (q->size == 0)
		return -1;
	int val = q->data[q->front];
	q->front = (q->front + 1) % N;
	q->size--;
	return val;
}

int frontMiddleBackQueuePopMiddle(FrontMiddleBackQueue *q)
{
	if (q->size == 0)
		return -1;
	int mid, last, next, val;
	mid = (q->front + (q->size - 1) / 2) % N;
	val = q->data[mid];
	last = (q->back ? q->back - 1 : N - 1);
	for (int i = mid; i != last; i = next) {
		next = (i + 1) % N;
		q->data[i] = q->data[next];
	}
	q->back = last;
	q->size--;
	return val;
}

int frontMiddleBackQueuePopBack(FrontMiddleBackQueue *q)
{
	if (q->size == 0)
		return -1;
	q->back = (q->back ? q->back - 1 : N - 1);
	q->size--;
	return q->data[q->back];
}

void frontMiddleBackQueueFree(FrontMiddleBackQueue *q)
{
	free(q);
}
