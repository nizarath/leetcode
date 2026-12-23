int secondHighest(char *s)
{       
        int top1 = -1, top2 = -1;
        for (int i = 0; s[i]; i++)
                if (isdigit(s[i])) {
                        int n = s[i] - '0';
                        if (n > top1) {
                                top2 = top1;
                                top1 = n;
                        } else if (n < top1 && n > top2)
                                top2 = n;
                }
        return top2;
}
