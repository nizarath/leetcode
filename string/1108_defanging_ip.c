char *defangIPaddr(char *addr)
{
        int len = strlen(addr);
        char *res = malloc(len + 7);    /* 6 for [][][] and 0 */
        int top = 0;
        for (int i = 0; addr[i]; i++) 
                if (addr[i] == '.') {
                        memcpy(res + top, "[.]", 3);
                        top += 3;
                } else
                        res[top++] = addr[i];
        res[top] = 0;
        return res;
}

