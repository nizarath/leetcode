static void word_rev(char *s, int n)
{
        for (int i = 0; i < n/2; i++) {
                char b = s[i];
                s[i] = s[n-i-1];
                s[n-i-1] = b;
        }
}

char *reverseWords(char *s)
{
        bool in_word = false;
        char *wstart;
        for (int i = 0; ; i++) {
                if (!in_word && s[i] != ' ' && s[i]) {
                        in_word = true;
                        wstart = s + i;
                } else if (in_word && (s[i] == ' ' || !s[i])) {
                        in_word = false;
                        word_rev(wstart, s + i - wstart);
                }
                if (!s[i])
                        break;
        }
        return s;
}

