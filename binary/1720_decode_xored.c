int *decode(int *encoded, int n, int first, int *n_ret)
{
        *n_ret = n+1;
        int *res = malloc((n+1)*sizeof(int));
        res[0] = first;
        for (int i = 1; i <= n; i++) 
                res[i] = res[i-1] ^ encoded[i-1];
        return res;
}

