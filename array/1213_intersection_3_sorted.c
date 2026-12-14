/* TODO: frequency approach does not use sorting fact;
 * also here it works because values are small */
int *arraysIntersection(int *arr1, int n1, int *arr2, int n2, int *arr3, int n3, int *nret)
{       
        int freq[2001] = { 0 };
        for (int i = 0; i < n1; i++)
                freq[arr1[i]]++;
        for (int i = 0; i < n2; i++)
                freq[arr2[i]]++;
        for (int i = 0; i < n3; i++)
                freq[arr3[i]]++;
        int n = 0;
        for (int i = 0; i < 2001; i++)
                if (freq[i] == 3)
                        n++;
        int *res = malloc(n * sizeof(int));
        *nret = n;
        int top = 0;
        for (int i = 0; i < 2001; i++)
                if (freq[i] == 3)
                        res[top++] = i;
        return res;
}

