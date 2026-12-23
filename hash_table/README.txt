Tasks marked "hash table" by leetcode, though many are solved by trees or other DS.
For building hash tables I so far use arrays with list chains and linear probing for 
resolving collisions, and K&R hashing for strings (prime arrsize preferred to avoid 
common factors with anything, hindering uniformity):
unsigned long long h = 0;
for (int i = 0; s[i]; i++)
	h = prime * h + s[i];
return h % arrsize;
