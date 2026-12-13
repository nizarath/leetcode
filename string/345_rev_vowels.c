/* n-bit 2-complement negative = 2^n - abs */
static bool is_vowel(char c)
{
        return strchr("aeiouAEIOU", c) != NULL;
}

char *reverseVowels(char *s)
{
        char *res = strdup(s);
        int l = 0;
        int r = strlen(res) - 1;
        while (l < r) {
                while (l < r && !is_vowel(res[l]))
                        l++; 
                while (l < r && !is_vowel(res[r]))
                        r--;
                if (l < r) {
                        char tmp = res[l];
                        res[l++] = res[r];
                        res[r--] = tmp;
                }
        }
        return res;
}

