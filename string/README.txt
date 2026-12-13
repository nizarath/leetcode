1. for parsing sentences into words simple state-machine is sufficient, 
 for example like this: (see also first chapters of K&R for wc skeleton)
	/* s is input string */
	bool in_word = false;
        char *wstart;	/* start of current word */
        for (int i = 0; ; i++) {
                if (!in_word && s[i] != ' ' && s[i]) {
                        in_word = true;
                        wstart = s + i;
                } else if (in_word && (s[i] == ' ' || !s[i])) {
                        in_word = false;
			/* (s + i - wstart) bytes from wstart are the word */
			/* process it -- strdup to some DS, reverse in place, 
				count etc. */
                }
                if (!s[i])
                        break;
        }
 logically it is "if(!in and wordchar) ... else if (in && spacechar)" but 
 checks for 0 are to handle situation when string ends in state "in word".

- more advanced tokenization is in the shell
- and another tokenization for strings with delimiters with possibly empty 
fields 
  (such as /etc/passwd, /etc/inittab), is described in my init, 
  getty and login -- unfortunately there is still no library solution to it, 
  there is non-POSIX BSD strsep and strtok and strtok_r do not 
   handle empty tokens.

2. () validators at least in current tasks simply maintain current nesting for 
both ( and )
   or have separate counts (for example, finding max nesting level)

3. evaluating expressions (assuming valid input after 2)
          +-----> eval tree (AST) (or direct evaluation once)
          |           ^         ^
    (rec. descend)    |         |
          |           V         V
          V          postfix   prefix
       infix <--------^
recursive descend after tokenization without intermediate form is used in my 
shell.

prefix<-->infix and postfix<-->prefix are rarer and I did not write, though 
they should be 
trivial. Note that postfix is not the mirror of prefix. For example 
pre(a+b*c) = +a*bc and post(a+b*c) = abc*+

- evaluation: eval tree postorder or RPN evaluation of stack of operands 
(leetcode 1628)

- infix to postfix translation (leetcode 1597)
stack holds '(' and operators (unlike evaluator), input parser puts ( in stack,
operand in output, when facing ) -- pops all current level until ( and discards 
it, 
when facing operator -- checks if anything in current level in stack has >= 
priority 
than and outputs it, and then the current operator

- usage examples: interpreters (UNIX shells, (g)awk, perl, Python, Lisp, 
Tcl/Tk), compilers, calculators (pcalc, bc)

- in evaluation trees operands=leaves, which is different conceptually
  from building binary tree of sequence of 
  equal-type tokens (such as tree of words or numbers), which requires 
specifying 
  both pre+post/pre+in/in+post orders with ambiguity in pre+post case (and with 
infix
  meaningless for M-ary tree)

4. more
- Sedgewick (longest blank substring with jump by previous max etc.)
- autocompletion can be done with trie DS
- Boyer-Moor string search algorithm
