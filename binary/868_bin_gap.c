int binaryGap(int n)
{       
        int max = 0, prev = -1;
        for (int i = 0; n > 0; n /= 2, i++)
                if (n & 1) {
                        if (prev != -1 && i - prev > max)
                                max = i - prev;
                        prev = i;
                }
        return max;
}

