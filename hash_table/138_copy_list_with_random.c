/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     struct Node *next;
 *     struct Node *random;
 * };
 */
#define MAX_138	 1000
static int idx[MAX_138];

/* O(N^2), TODO: improve to O(N) and O(1) memory */
struct Node *copyRandomList(struct Node *head)
{       
	int i = 0, j;
	struct Node *p, *t, *nhead = NULL, **np = &nhead;
	for (p = head; p; p = p->next, i++, np = &(*np)->next) {
		*np = malloc(sizeof(**np));
		(*np)->val = p->val;
		if (!p->random) {
			idx[i] = -1;
			(*np)->random = NULL;   /* can be here or below */
			continue;
		}
		j = 0;
		for (t = head; t; t = t->next, j++)
			if (t == p->random) {
				idx[i] = j;
				break;
			}
	}
	*np = NULL;     /* end of new list */
	i = 0;
	for (p = nhead; p; p = p->next, i++) {
		if (idx[i] == -1)
			continue;
		t = nhead;
		for (j = 0; j < idx[i]; j++)
			t = t->next;
		p->random = t;
	}
	return nhead;
}
