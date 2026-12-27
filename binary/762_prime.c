#define NELEM(arr)      (sizeof(arr)/sizeof(arr[0]))

static int nones(int num)
{
        int n = 0;
        for (; num > 0; num >>= 1)
                n += (num & 1);
        return n;
}

static bool is_prime(int num)
{
        int n = nones(num);
        /* constraints: num <= 10^6 */
        int primes[] = { 2, 3, 5, 7, 11, 13, 17, 19 };
        for (int i = 0; i < NELEM(primes); i++)
                if (n == primes[i])
                        return true;
        return false;
}

int countPrimeSetBits(int left, int right)
{
        int n = 0;
        for (int num = left; num <= right; num++)
                if (is_prime(num))
                        n++;
        return n;
}

