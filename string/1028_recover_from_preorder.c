/* ------------------ recover from preorder traversal ---------------- */
/* divide and conquer */
struct TreeNode *do_recoverFromPreorder(char *s, int len, int level)
{
	if (len == 0)
		return NULL;
	struct TreeNode *node = malloc(sizeof(*node));
	sscanf(s, "%d", &node->val);
	int i;
	for (i = 0; isdigit(s[i]); i++)
		;
	if (i >= len) {
		node->left = NULL;
		node->right = NULL;
	} else {
		/* here it will always skip level+1 -s */
		for (; s[i] == '-'; i++)
			;
		int start_l = i;
		/* here finding the next substr of length level+1 if exists */
		int end_l = -1, j;
		for (; i < len; i++) {
			if (s[i] != '-')
				continue;
			int n = 0;
			for (j = i; s[j] == '-'; j++)
				n++;
			if (n == level + 1) {
				end_l = i;
				break;
			}
			i = j - 1;      /* skip remaining dashes, or wrong "true" further */
		}
		if (end_l == -1) {
			end_l = i;
			node->right = NULL;
		} else {
			/* end_l set, need to set start_r, end_r */
			int start_r = j;
			int end_r = len;
			node->right = do_recoverFromPreorder(s + start_r,
					end_r - start_r, level + 1);
		}
		node->left = do_recoverFromPreorder(s + start_l,
				end_l - start_l, level + 1);
	}
	return node;
}

struct TreeNode *recoverFromPreorder(char *traversal)
{
	return do_recoverFromPreorder(traversal, strlen(traversal), 0);
}
