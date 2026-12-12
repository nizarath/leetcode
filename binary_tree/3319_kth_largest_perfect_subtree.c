struct res {
	bool is_perfect;
	int size;
};

static struct res is_perfect(struct TreeNode *node, int *sizes, int *top)
{
	if (!node)
		return (struct res){ true, 0 };
	struct res lres = is_perfect(node->left, sizes, top);
	struct res rres = is_perfect(node->right, sizes, top);
	struct res res;
	if (lres.is_perfect && rres.is_perfect && lres.size == rres.size) {
		res.is_perfect = true;
		res.size = lres.size + rres.size + 1;
		sizes[(*top)++] = res.size;
	} else {
		res.is_perfect = false;
		res.size = 0;
	}
	return res;
}

static int icmp(const void *ap, const void *bp)
{
	int a = *(int *)ap;
	int b = *(int *)bp;
	return (a < b) - (a > b);
}

int kthLargestPerfectSubtree(struct TreeNode *root, int k)
{
	int sizes[2000];
	int top = 0;
	struct res res = is_perfect(root, sizes, &top);
	qsort(sizes, top, sizeof(int), icmp);
	return top < k ? -1 : sizes[k - 1];
}
