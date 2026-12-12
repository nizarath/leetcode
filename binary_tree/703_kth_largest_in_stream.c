typedef struct {
	int *heap;
	int size;
	int k;
} KthLargest;

static void swap(int *a, int *b)
{
	int t = *a;
	*a = *b;
	*b = t;
}

static void sift_up(int *h, int i)
{
	while (i > 0 && h[i] < h[(i - 1) / 2]) {
		swap(&h[i], &h[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

static void sift_down(int *h, int n, int i)
{
	while (1) {
		int smallest = i;
		int l = 2 * i + 1;
		int r = 2 * i + 2;

		if (l < n && h[l] < h[smallest])
			smallest = l;
		if (r < n && h[r] < h[smallest])
			smallest = r;
		if (smallest == i)
			break;

		swap(&h[i], &h[smallest]);
		i = smallest;
	}
}

int kthLargestAdd(KthLargest *obj, int val)
{
	if (obj->size < obj->k) {
		obj->heap[obj->size] = val;
		sift_up(obj->heap, obj->size++);
	} else if (val > obj->heap[0]) {
		obj->heap[0] = val;
		sift_down(obj->heap, obj->size, 0);
	}
	return obj->heap[0];
}

KthLargest *kthLargestCreate(int k, int *nums, int n)
{
	KthLargest *obj = malloc(sizeof(*obj));
	obj->heap = malloc(sizeof(int) * k);
	obj->size = 0;
	obj->k = k;

	for (int i = 0; i < n; i++)
		kthLargestAdd(obj, nums[i]);

	return obj;
}

void kthLargestFree(KthLargest *obj)
{
	free(obj->heap);
	free(obj);
}
