/* TODO: other solution with depth analysis */
struct Node *lowestCommonAncestor(struct Node *p, struct Node *q)
{
	struct Node *a = p, *b = q;
	while (a != b) {
		a = a ? a->parent : q;
		b = b ? b->parent : p;
	}
	return a;
}
