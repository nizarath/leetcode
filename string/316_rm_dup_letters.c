char *removeDuplicateLetters(char *s)
{
        char res[10001];
        int top = 0;
        for (int i = 0; s[i]; i++) {
                bool appeared = false;
                for (int j = 0; j < top; j++)
                        if (res[j] == s[i]) {
                                appeared = true;
                                break;
                        }
                if (appeared)
                        continue;
                if (top == 0 || s[i] >= res[top - 1]) {
                        res[top++] = s[i];
                        continue;
                }
                for ( ; top && s[i] < res[top - 1]; top--) {
                        bool appears = false;
                        for (int j = i + 1; s[j]; j++)
                                if (s[j] == res[top - 1]) {
                                        appears = true;
                                        break;
                                }
                        if (!appears)
                                break;
                }
                res[top++] = s[i];
        }
        res[top] = 0;
        return strdup(res);
}

