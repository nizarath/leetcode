struct ZigzagIterator {
        int *arr;
        int top;
        int size;
};

struct ZigzagIterator *zigzagIteratorCreate(int *v1, int n1, int *v2, int n2)
{
        struct ZigzagIterator *it = malloc(sizeof(*it));
        it->size = n1 + n2;
        it->arr = it->size ? malloc(it->size * sizeof(int)) : NULL;
        it->top = 0;
        for (int i = 0; i < n1 || i < n2; i++) {
                if (i < n1)
                        it->arr[it->top++] = v1[i];
                if (i < n2)
                        it->arr[it->top++] = v2[i];
        }
        it->top = 0;
        return it;
}

bool zigzagIteratorHasNext(struct ZigzagIterator *it)
{
        return it->top < it->size;
}

int zigzagIteratorNext(struct ZigzagIterator *it)
{
        return it->arr[it->top++];
}

void zigzagIteratorFree(struct ZigzagIterator *it)
{
        free(it->arr);
        free(it);
}

