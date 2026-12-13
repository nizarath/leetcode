int isPrefixOfWord(char *sentence, char *word)
{
        char **words = malloc(strlen(sentence) * sizeof(char *));
        int top = 0;
        bool in_word = false;
        int wstart;
        char c = '$';   /* whatever */
        for (int i = 0; c; i++) {
                c = sentence[i];
                if (!in_word && isalpha(c)) {
                        in_word = true;
                        wstart = i;
                } else if (in_word && (c == ' ' || !c)) {
                        in_word = false;
                        words[top] = malloc(i - wstart + 1);
                        memcpy(words[top], sentence + wstart, i - wstart);
                        words[top][i - wstart] = 0;
                        top++;
                }
        }
        int idx = -1;
        for (int i = 0; i < top; i++)
                if (!strncmp(words[i], word, strlen(word))) {
                        idx = i + 1;
                        break;
                }
        for (int i = 0; i < top; i++)
                free(words[i]);
        free(words);
        return idx;
}

