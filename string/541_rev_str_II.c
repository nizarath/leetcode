char *reverseStr(char *s, int k)
{
        int len = strlen(s);
        char *new = strdup(s);
        for (int i = 0; i < len; i += 2*k) { 
                int seg_len = k <= len - i ? k : len - i;
                for (int j = 0; j < seg_len/2; j++) {
                        char b = new[i + j];
                        new[i + j] = new[i + seg_len - j - 1];
                        new[i + seg_len - j - 1] = b;
                }
        }
        return new;
}

