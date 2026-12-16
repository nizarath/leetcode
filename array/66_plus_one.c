int *plusOne(int *digits, int n, int *n_size)
{
        /* anyway allocate n+1, and use n/n+1 in return */
        int *res = malloc((n+1) * sizeof(int));
        int carry = 1;
        for (int i = n-1; i >= 0; i--) {
                res[i] = (digits[i] + carry) % 10;
                carry = digits[i] + carry >= 10;
        }
        if (carry) {
                memmove(res + 1, res, n*sizeof(int));
                res[0] = 1;
                *n_size = n+1;
        } else
                *n_size = n;
        return res;
}

