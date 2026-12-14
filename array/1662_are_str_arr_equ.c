bool arrayStringsAreEqual(char **list1, int n1, char **list2, int n2)
{
        char buf1[1001], buf2[1001];
        int top1 = 0, top2 = 0;
        for (int i = 0; i < n1; i++) {
                int l = strlen(list1[i]);
                memcpy(buf1 + top1, list1[i], l);
                top1 += l;
        }
        for (int i = 0; i < n2; i++) {
                int l = strlen(list2[i]);
                memcpy(buf2 + top2, list2[i], l);
                top2 += l;
        }
        if (top1 != top2)
                return false;
        buf1[top1] = 0;
        buf2[top2] = 0;
        return strcmp(buf1, buf2) == 0;
}

