/* O(N^2) given the constraints */
int strStr(char *S, char *s)
{
   for (int i = 0; S[i]; i++) {
           int match = 1;
           for (int j = 0; s[j]; j++)
                   if (s[j] != S[i + j]) {
                           if (!S[i + j])
                                   return -1;
                           match = 0;
                           break;
                   }
           if (match)
                   return i;
   }
   return -1;
}

