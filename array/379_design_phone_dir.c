/* like simplified buffer cache but inside an array;
 * -1 means end of free list, -2 means value is used
 *  (the "data" is index itself according to the task), 
 *  and >=0 means next value in free list
 */
typedef struct {
	int *arr;
	int n;
	int free_head;  /* either -1 or >= 0 */
} PhoneDirectory;

PhoneDirectory *phoneDirectoryCreate(int n)
{
	PhoneDirectory *dir = malloc(sizeof(*dir));
	dir->arr = malloc(n * sizeof(int));
	dir->n = n;
	for (int i = 0; i < n - 1; i++)
		dir->arr[i] = i + 1;
	dir->arr[n - 1] = -1;
	dir->free_head = 0;
	return dir;
}

int phoneDirectoryGet(PhoneDirectory *dir)
{
	if (dir->free_head == -1)
		return -1;
	int free = dir->free_head;
	dir->free_head = dir->arr[free];
	dir->arr[free] = -2;
	return free;
}

bool phoneDirectoryCheck(PhoneDirectory *dir, int idx)
{
	return dir->arr[idx] != -2;
}

void phoneDirectoryRelease(PhoneDirectory *dir, int idx)
{
	if (dir->arr[idx] != -2)
		return;
	dir->arr[idx] = dir->free_head;
	dir->free_head = idx;
}

void phoneDirectoryFree(PhoneDirectory *dir)
{
	free(dir->arr);
	free(dir);
}
