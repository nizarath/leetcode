char *generateTheString(int n)
{
        char *res = malloc(n + 1);
        if (n % 2)
                memset(res, 'a', n);
        else {
                memset(res, 'a', n - 1);
                res[n-1] = 'b';
        }
        res[n] = 0;
        return res;
}

