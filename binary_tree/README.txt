1. "Core" patterns:
- dfs recursion gathering and returning some property of the tree among 
subtrees to decide
  how the global output (passed by pointers from the caller) is updated -- 
  with leetcode_fun() and static ... do_leetcode_fun() pairs.
- unlike BFS below there is no one way to write this, good programmer must
  immediately see DFS recursion to my opinion for each recursive task at hand,
  whether for trees or graph problems.
- for traversals (where recursive solution is trivial) the stack must hold
  structs with nodes and current state (whether the node was found first or no)
- everything related to level or zigzag order, is done by simple BFS, for 
example, like this:
	struct TreeNode *queue[N];	/* or malloc */
	int head = 0, tail = 0;
	queue[tail++] = root;
	while (tail > head) {
		int nlevel = tail - head; 
		/* task-specific processing */
		/* ... */
		/* BFS */
		for (int i = 0; i < nlevel; i++) {
			struct TreeNode *node = queue[head++];
			res[res_top][i] = node->val;
			if (node->left)
				queue[tail++] = node->left;
			if (node->right)
				queue[tail++] = node->right;
		}
	}
 nlevel ensures not touching nodes added for the next level.
- finding LCA: 1) DFS recursion returning true when value is found in subtree,
  with LCA being the (only) node so that recursion returned true from its left AND its right
  child (or all children for M-ary tree) 
  or 
  2) 2-pointer algorithm for binary tree where each node has additional parent pointer

2. converting between DS
- serializing and deserializing the tree -- is based on divide-and-conquer 
recursion
  (preorder + postorder / preorder + inorder / postorder + inorder -> tree)
- each M-ary tree can be converted to binary tree with sibling and children 
pointers 
  instead of left and right
- and binary tree can be coded as binary string:
  btree = (0) or (1+btree+btree) with + meaning concat.

3. my kernel does not (yet) use trees for simplicity case, in fact
  relying on multilists for process hierarchy with child and sibling pointer 
dummy heads, 
  and with table of linked lists for sleeping and waiting processes in 
scheduler.

4. Some properties of binary trees (however this is way redundant for what I 
have 
   seen in LeetCode so far), based on Sedgewick:
- "internal" and "external" nodes -- based on Sedgewick, i.e. external is null 
ptr, 
  and internal are all normal ptrs (including root and leaves).
- level(root)=0, level(node)=level(par)+1
- for N internal: N+1 external, N-1 edges (without root ptr) for internal, N+1 
for external
- h(tree) = max(levels) including externals
- ceil(log2(N+1)) <= h(N) <= N-1 (degenerate case)
- N(leaves) <= ceil(N/2)
- path length = sum(levels) = IPL + EPL = 2(N + IPL) (see below)
- IPL = sum(IPL(subtrees of root)) + N-1
- EPL = 2*N + IPL (starting with external node, replace by internal + 2 
external, for N nodes)
Note that tasks requiring height sometimes mean h+1 rather than h.

4* properties of M-ary trees:
- N internal, 1 + (M-1)*N external,
- height derivation (M=2): max(h) = ceil(log2(N+1)), when tree can be partially 
or fully
  filled: 2^(h-1) - 1 < N <= 2^h - 1 (as 2^0 + 2^1 + ... + 2^(h-1) = 2^h - 1) 
between
  two levels, so 2^(h-1) < N+1 <= 2^h, h-1 < log2(N+1) <= h, which is meaning 
of ceil in C
- totally similar with M instead of 2 and progression formulas instead of 
binary property

