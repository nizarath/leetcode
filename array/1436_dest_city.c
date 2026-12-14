char *destCity(char ***paths, int npaths, int *n_col)
{
        char **pair = paths[0];
        while (1) {
                char *dst = pair[1];
                bool found = false;
                for (int i = 0; i < npaths; i++)
                        if (!strcmp(paths[i][0], pair[1])) {
                                pair = paths[i];
                                found = true;
                                break;
                        }
                if (!found)
                        return pair[1];
        }
        return NULL;
}

