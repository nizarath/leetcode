bool areNumbersAscending(char *s)
{
        bool in_word = false;
        char buf[201];
        int last = -1, num, wstart;
        for (int i = 0; ; i++) {
                char c = s[i];
                if (!in_word && c != ' ' && c) {
                        in_word = true;
                        wstart = i;
                } else if (in_word && (c == ' ' || !c)) {
                        in_word = false;
                        if (isdigit(s[wstart])) {
                                memcpy(buf, s + wstart, i - wstart);
                                buf[i - wstart] = 0;
                                sscanf(buf, "%d", &num);
                                if (last != -1 && num <= last)
                                        return false;
                                last = num;
                        }
                }
                if (!c)
                        break;
        }
        return true;
}
