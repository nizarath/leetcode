/* by constraints chars are all a-z */
int firstUniqChar(char *s)
{
        int occur[26] = { 0 };
        int first_pos[26];
        for (int i = 0; i < 26; i++)
                first_pos[i] = -1;
        for (int i = 0; s[i]; i++) {
                int ind = s[i] - 'a';
                occur[ind]++;
                if (first_pos[ind] == -1)
                        first_pos[ind] = i;
        }
        /* find smallest first_pos among those where occur=1 */
        int smallest_pos = 300000;      /* above constraint, or accum. len */
        for (int i = 0; i < 26; i++)
                if (occur[i] == 1 && first_pos[i] < smallest_pos)
                        smallest_pos = first_pos[i];
        return smallest_pos < 300000 ? smallest_pos : -1;
}

