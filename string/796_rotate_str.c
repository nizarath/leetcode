bool rotateString(char *s, char *goal)
{
        int l = strlen(s);
        if (l != strlen(goal))
                return false;
        char *buf = malloc(2 * l + 1);
        strcpy(buf, s);
        strcat(buf, s);
        bool res = strstr(buf, goal) != NULL;
        free(buf);
        return res;
}

