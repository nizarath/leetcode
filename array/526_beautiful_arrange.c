/* n arg stored position which we fill, and mask stores used numbers put there */

static int nmax;

static int ways(int n, int mask)
{
        if (n == 0)
                return 1;
        int nways = 0;
        for (int i = 1; i <= nmax; i++)
                if ((mask & (1 << (i - 1))) == 0 &&
                                (n % i == 0 || i % n == 0))
                        nways += ways(n-1, mask | (1 << (i - 1)));
        return nways;
}

int countArrangement(int n)
{
        nmax = n;
        return ways(nmax, 0);
}

