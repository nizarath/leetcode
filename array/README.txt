1. array is the most basic data structure, but C does not offer array variable 
as 
one object, rather allocating enough storage and using array name as fixed 
virtual
address. 
int arr[10]; allocates 10 sizeof(int) bytes in stack (assuming local var), 
while int *arr; allocates only pointer containing old trash from stack as 
address if left uninitialized, and passing them to function copies either 
array start address or that trash value, losing compiler-visible 
length of array in the first case without extra argument.
This is extremely basic and absence of such API as below or its alternative 
by struct wrappers already shows a lack of even grains of understanding 
unfortunately extremely common these days.
The drawback of leetcode API is that it is redundant in many tasks where
*nret == n.

- bloated leetcode API for returning 2D arrays can be thus done like this:
int **leetcode_fun(int *input, int n, int *nret, int **n_col)
{
	/* process input, suppose output must have N rows */
	*nret = N;
	int **res = malloc(N * sizeof(int *));
	*n_col = malloc(N * sizeof(int));
	for (int i = 0; i < N; i++) {
		(*n_col)[i] = size of row i; /* rugged array case */
		res[i] = malloc(size of row i * sizeof(int));
	}
	/* logic */
	return res;	/* n_col and nret are returned by pointers */
}

2. two sum algorithms -- instead of trivial O(N^2), array is sorted and two
 pointers approach each other, giving O(NlogN).
Three sum is done by O(N^2logN) by looping and calling two_sum which can be 
improved by hashing but is surprisingly enough for all leetcode test cases
(probably aiming just to filter out O(N^3) solutions).

3. slow/fast pointers (see finding middle or cycle in linked list) also 
  appear in 287 for fast finding of duplicates treating values as indexes.

4. array of structs are basic pattern to sort something by one field and
  return the other
