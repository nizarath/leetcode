static bool is_min(struct ListNode *node, struct ListNode *prev)
{
	return node->val < prev->val && node->val < node->next->val;
}

static bool is_max(struct ListNode *node, struct ListNode *prev)
{
	return node->val > prev->val && node->val > node->next->val;
}

int *nodesBetweenCriticalPoints(struct ListNode *head, int *nret)
{
	struct ListNode *p, *prev;
	prev = head;
	int first_crit = 0, prev_crit = 0, min_dist = INT_MAX;
	int i = 1;
	for (p = head; p; i++, prev = p, p = p->next) {
		if (p == head || !p->next)      /* skip edge */
			continue;
		if (is_min(p, prev) || is_max(p, prev)) {
			if (first_crit == 0) {
				first_crit = i;
				prev_crit = i;
			} else if (i - prev_crit < min_dist) {
				min_dist = i - prev_crit;
			}
			prev_crit = i;
		}
	}
	int *res = malloc(2 * sizeof(int));
	if (first_crit == prev_crit) {
		res[0] = -1;
		res[1] = -1;
	} else {
		res[0] = min_dist;
		res[1] = prev_crit - first_crit;
	}
	*nret = 2;
	return res;
}

