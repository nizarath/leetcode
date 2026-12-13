char *reformatNumber(char *number)
{
        char digits[101];
        int ndig = 0;
        for (int i = 0; number[i]; i++)
                if (isdigit(number[i]))
                        digits[ndig++] = number[i];
        char *res = malloc(2 * ndig + 1);
        int top = 0, i = 0;
        for (; ndig - i > 4; top += 3, i += 3) {
                if (top > 0)
                        res[top++] = '-';
                memcpy(res + top, digits + i, 3);
        }
        if (top > 0)
                res[top++] = '-';
        /* now remains either 2, 3 or 4 digits */
        if (ndig - i == 4) {
                res[top++] = digits[i++];
                res[top++] = digits[i++];
                res[top++] = '-';
                res[top++] = digits[i++];
                res[top++] = digits[i++];
        } else {
                memcpy(res + top, digits + i, ndig - i);
                top += ndig - i;
        }
        res[top] = 0;
        return res;
}
