/* TODO: O(1) mem? */
void duplicateZeros(int *arr, int n)
{
        int *tmp = malloc(n * sizeof(int));
        int top = 0;
        for (int i = 0; i < n && top < n; i++) {
                tmp[top++] = arr[i];
                if (arr[i] == 0 && top < n)
                        tmp[top++] = 0;
        }
        memcpy(arr, tmp, n * sizeof(int));
        free(tmp);
}

