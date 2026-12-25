struct ListNode *getIntersectionNode(struct ListNode *la, struct ListNode *lb)
{
	struct ListNode *pa, *pb;
	int na = 0, nb = 0;
	for (pa = la; pa; pa = pa->next)
		na++;
	for (pb = lb; pb; pb = pb->next)
		nb++;
	pa = la;
	pb = lb;
	if (na > nb)
		for (int i = 0; i < na - nb; i++)
			pa = pa->next;
	else
		for (int i = 0; i < nb - na; i++)
			pb = pb->next;
	for (; pa != pb; pa = pa->next, pb = pb->next)
		;
	return pa;      /* either NULL or intersection */
}
