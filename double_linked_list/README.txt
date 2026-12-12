Similar double-linked dummy-headed list allowing O(1) access is heavily used in the kernel,
in particular for inode and buffer cache (hash table of lists with linear probing resolution of collisions and independent pair of free list pointers).
