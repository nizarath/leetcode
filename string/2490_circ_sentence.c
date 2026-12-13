bool isCircularSentence(char *sentence)
{
        int i;
        for (i = 0; sentence[i]; i++) {
                char c = sentence[i];
                if (c == ' ' && sentence[i+1] != sentence[i-1])
                        return false;
        }
        return sentence[i-1] == sentence[0];
}

