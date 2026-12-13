#define MAX(a,b)        ((a)>(b) ? (a):(b))

static void str_rev(char *s)
{       
        int len = strlen(s);
        for (int i = 0; i < len/2; i++) {
                char b = s[i];
                s[i] = s[len-i-1]; 
                s[len-i-1] = b; 
        }       
}               

char *addStrings(char *a, char *b)
{
        int l1 = strlen(a);
        int l2 = strlen(b); 
        int l = MAX(l1, l2) + 1;
        char *res = malloc(l + 1);
        int top = 0, carry = 0;
        int i1 = l1 - 1, i2 = l2 - 1;
        for (; i1 >= 0 && i2 >= 0; i1--, i2--) {
                int val = carry + (a[i1] - '0') + (b[i2] - '0');
                res[top++] = val % 10 + '0';
                carry = val / 10;
        }
        for (; i1 >= 0; i1--) { 
                int val = carry + (a[i1] - '0');
                res[top++] = val % 10 + '0';
                carry = val / 10;
        }
        for (; i2 >= 0; i2--) {
                int val = carry + (b[i2] - '0');
                res[top++] = val % 10 + '0';
                carry = val / 10;
        }
        if (carry)
                res[top++] = '1';
        res[top] = 0;
        str_rev(res);
        return res;
}

