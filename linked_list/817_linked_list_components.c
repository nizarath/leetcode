int numComponents(struct ListNode *head, int *nums, int n)
{
	int nc = 0;
	int in_comp = 0;
	for (struct ListNode *p = head; p; p = p->next) {
		bool found = false;
		for (int i = 0; i < n; i++)
			if (nums[i] == p->val) {
				found = true;
				break;
			}
		if (!in_comp && found) {
			in_comp = 1;
			nc++;
		} else if (in_comp && !found)
			in_comp = 0;
	}
	return nc;
}
