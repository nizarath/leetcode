/*
 * all k lists have at least n/k elements + first n % k have one extra 
 */
struct ListNode **splitListToParts(struct ListNode *head, int k, int *nret)
{
	int n = 0;
	for (struct ListNode *p = head; p; p = p->next)
		n++;
	int nbase = n / k;
	int nextra = n % k;
	struct ListNode **res = malloc(k * sizeof(*res));
	struct ListNode *p = head, *next;
	for (int i = 0; i < k; i++) {
		res[i] = p;
		int len = nbase + (i < nextra);
		for (int j = 0; j < len - 1; j++)
			p = p->next;
		if (p) {
			next = p->next;
			p->next = NULL;
			p = next;
		}
	}
	*nret = k;
	return res;
}
