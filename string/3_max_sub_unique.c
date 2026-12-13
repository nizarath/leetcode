/* TODO: redo with O(N) sliding window */
int lengthOfLongestSubstring(char *s)
{
        int max_len = 0;
        for (int i = 0; s[i]; i++) {
                int seen[128] = { 0 };
                int len = 0;
                for (int j = i; s[j]; j++) {
                        if (seen[s[j]])
                                break;
                        seen[s[j]] = 1;
                        len++;
                }
                if (len > max_len)
                        max_len = len;
        }
        return max_len;
}

