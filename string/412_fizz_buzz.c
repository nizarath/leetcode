char **fizzBuzz(int n, int *nret)
{
        char **res = malloc(n * sizeof(char *));
        *nret = n;
        for (int i = 1; i <= n; i++) {
                if (i % 15 == 0)
                        res[i-1] = strdup("FizzBuzz");
                else if (i % 3 == 0)
                        res[i-1] = strdup("Fizz");
                else if (i % 5 == 0)
                        res[i-1] = strdup("Buzz");
                else {
                        char buf[10];
                        sprintf(buf, "%d", i);
                        res[i-1] = strdup(buf);
                }
        }
        return res;
}

