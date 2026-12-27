/* TODO: with hashset rather than trie */
/*
 * O(31*N) size, O(31*N) time 
 *
 * for each new number -- (1) insert in trie based on number structure,
 *   and then (2) each new element goes into tree skipping halfs which do not give
 *   different highest bits, and updates max_xor if needed, (3) stored in trie.
 *
 *   in other bitwise tasks only (2) has to change.
 *
 *  . means a node
 *
 *     .
 *   0/ \1 
 *   .   .   (level 1)
 * 0/\1 0/\1
 * .  . .  . (level 2)
 *   ~~~~~
 * ................ (level 31)
 *
 * in leet task "max XOR" maximum leaves on level 31 are not 2^31, but 2*10^5 (if all are unique).
 * Static alloc:
 * 1) brute force: imagine 2*10^5 independent paths and allocate 31*2*10^5+1 nodes.
 * 2) efficient: Every level can have at most min(2^l, N) nodes. Levels to fill fully: 0-17,
 *  then levels 18-31: each 200000.
 *  Total: 2^18 - 1 + 14*200000 = 3062143.
 *
 *  To reduce size twice store left/right as array int32 indx, and new trie_index is just ++last
 */
#define MAX_NODES       3062143

struct trie_node {
        int32_t z, o;
};

static struct trie_node trie[MAX_NODES];
static int32_t trie_index;

static int32_t new_node(void)
{
        trie[trie_index].z = 0;
        trie[trie_index].o = 0;
        return trie_index++;
}

static void insert(int num)
{
        int cur = 0;
        for (int i = 30; i >= 0; i--) {
                int b = (num >> i) & 1;
                if (b == 0) {
                        if (trie[cur].z == 0)
                                trie[cur].z = new_node();
                        cur = trie[cur].z;
                } else {
                        if (trie[cur].o == 0)
                                trie[cur].o = new_node();
                        cur = trie[cur].o;
                }
        }
}

/* finds maximum xor of new candidate with everyone in the trie */
static int xor_new(int num)
{
        int max_xor = 0;
        int cur = 0;
        for (int i = 30; i >= 0; i--) {
                int b = (num >> i) & 1;
                if (b == 0) {
                        if (trie[cur].o) {
                                max_xor |= (1 << i);
                                cur = trie[cur].o;
                        } else          /* guaranteed to exist */
                                cur = trie[cur].z;
                } else {
                        if (trie[cur].z) {
                                max_xor |= (1 << i);
                                cur = trie[cur].z;
                        } else          /* guaranteed to exist */
                                cur = trie[cur].o;
                }
        }
        return max_xor;
}

int findMaximumXOR(int *arr, int n)
{
        trie_index = 0; /* restart on each new test */
        new_node();     /* root */
        int max_xor = 0;
        for (int i = 0; i < n; i++) {
                insert(arr[i]);
                int cur_xor = xor_new(arr[i]);
                if (cur_xor > max_xor)
                        max_xor = cur_xor;
        }
        return max_xor;
}

