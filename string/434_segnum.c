int countSegments(char *s)
{
        int nseg = 0, in_seg = 0;
        for (int i = 0; s[i]; i++)
                if (s[i] != ' ' && !in_seg) {
                        in_seg = 1;
                        nseg++;
                } else if (s[i] == ' ' && in_seg) {
                        in_seg = 0;
                }
        return nseg;
}

