char **findRestaurant(char **list1, int n1, char **list2, int n2,   
                        int *nret)
{
        int min = INT_MAX;
        char **res = malloc(1000 * sizeof(char *));
        int top = 0;
        for (int i = 0; i < n1; i++)
                for (int j = 0; j < n2; j++)
                        if (!strcmp(list1[i], list2[j])) {
                                if (i + j < min) {
                                        min = i + j;
                                        top = 0;
                                        res[top++] = strdup(list1[i]);
                                } else if (i + j == min) {
                                        res[top++] = strdup(list1[i]);
                                }
                        }
        *nret = top;
        return res;
}

