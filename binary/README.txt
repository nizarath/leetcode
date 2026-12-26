These binary operation tasks I roughly group in two:
- on the one hand, "Tanenbaum" level every programmer must master, such as binary 
  and hexademical arithmetics, and how character, integer, or floating numbers are 
  coded in memory and LE/BE issues, and where the bridge between compiler and data types 
  exists (for example, in C comparing int and unsigned casts int to unsigned and emits 
  JA instructions for x86, while comparing two ints will emit JGT instructions which 
  use different circuits for either signed or unsigned comparison, but of same bits 
  in same registers -- in this case there are both language policy and translation).
  Such are most crucial in languages like C, where both types and their implementation 
  must be known to programmer -- on the level between language like B where programmer 
  must choose operators of language depending on the content like in assembly, and 
  stricly typed languages. 
- or, many hacks which 1) should be used AND 2) should be isolated, such as 
  x & (-x) -- rightmost set bit, x &= (x - 1) clearing rightmost 1, l + (r - l) / 2
  instead of (l + r) / 2 (which I have in all bsearch examples), or 
  (x > y) - (x < y) which I use in all int comparators.
