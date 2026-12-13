/* C implementation is much trickier and more interesting than languages 
 * where stuff described below is given (everything >= C++) because of 
 * non-trivial algorithm building. New node is always inserted either as 
 * L->right or R->left where L/R are its immediate predecessor/successor in 
 * sense of order of sorted already-present values. One of them is always 
 * ancestor of other and hence the depth where new element is inserted (not 
 * the depth of the whole tree, but that is just a maximum of such values) is 
 * depth(x) = 1 + max(depth(L), depth(R)). We know L and R knowing just 
 * values inserted before x, there is no need to know tree links (the whole 
 * reason of this algorithm is avoiding building the tree since in skewed 
 * case that is O(N^2)). Knowing L and R fast requires list to be sorted 
 * already. But to avoid O(n)->O(n^2) insertion of each new node into list 
 * (either with O(n) moving of array or traversing the list, depending on 
 * list implementation with array or list itself) -- we go backwards in time, 
 * having the sorted 1, 2, ... n double-linked list beforehand and going 
 * backwards in insertion order, removing each element in O(1) time, and 
 * recording its L/R neighbours. When all L/R values for each i are recorded, 
 * normal forward traversal just updates depth-s in O(n), updating max. depth 
 * and returning it -- in total O(n) time.* P.S. Writing this without using 
 * extra-DS makes this problem deserving "Hard" label.
 */
struct elem {
	int prev;
	int next;
	int L;
	int R;
	int depth;
};

int maxDepthBST(int *order, int norder)
{
	struct elem *elems = calloc(norder + 2, sizeof(*elems));
	for (int i = 1; i <= norder; i++) {
		elems[i].prev = i - 1;
		elems[i].next = i + 1;
	}
	elems[norder].next = 0;
	for (int i = norder - 1; i >= 0; i--) {
		int x = order[i];
		int prev = elems[x].prev;
		int next = elems[x].next;
		/* finding L/R */
		elems[x].L = prev;
		elems[x].R = next;
		/* removal from list */
		elems[prev].next = next;
		elems[next].prev = prev;
	}
	int max_depth = 0;
	for (int i = 0; i < norder; i++) {
		int x = order[i];
		int depth_l = elems[elems[x].L].depth;
		int depth_r = elems[elems[x].R].depth;
		elems[x].depth = 1 + MAX(depth_l, depth_r);
		max_depth = MAX(max_depth, elems[x].depth);
	}
	free(elems);
	return max_depth;
}
