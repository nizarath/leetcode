int closestTarget(char **words, int n, char *target, int start)
{
        int rdist = 0;
        for (int i = start; ; i = (i + 1) % n, rdist++)
                if (!strcmp(words[i], target)) 
                        break;
                else if (i == start && rdist > 0)
                        return -1;
        int ldist = 0;
        for (int i = start; ; i = (i - 1 + n) % n, ldist++)
                if (!strcmp(words[i], target))
                        break;
        return rdist < ldist ? rdist : ldist;
}

