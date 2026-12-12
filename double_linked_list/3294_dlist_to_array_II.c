/* reuses List->Array I */
static int *do_toArray(struct Node *head, int *nret)
{
	int n = 0;
	for (struct Node *p = head; p; p = p->next)
		n++;
	int *res = malloc(n * sizeof(int));
	*nret = n;
	int top = 0;
	for (struct Node *p = head; p; p = p->next)
		res[top++] = p->val;
	return res;
}

int *toArray(struct Node *node, int *nret)
{
	while (node->prev)
		node = node->prev;
	return do_toArray(node, nret);
}
