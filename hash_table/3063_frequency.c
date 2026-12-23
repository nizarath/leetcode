struct ListNode *frequenciesOfElements(struct ListNode *head)
{       
	int freqs[100000] = { 0 };
	for (struct ListNode *p = head; p; p = p->next)
		freqs[p->val - 1]++;
	struct ListNode *res = NULL;
	struct ListNode **p = &res;
	for (int i = 0; i < 100000; i++)
		if (freqs[i]) {
			*p = malloc(sizeof(**p));
			(*p)->val = freqs[i];
			p = &(*p)->next;
		}
	*p = NULL;
	return res;
}
