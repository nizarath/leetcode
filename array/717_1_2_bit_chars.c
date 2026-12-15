bool isOneBitCharacter(int *bits, int n)
{
        int in_2 = 0;
        for (int i = 0; i < n - 1; i++) {
                int c = bits[i];
                if (!in_2 && c == 1)
                        in_2 = 1;
                else if (in_2 && (c == 1 || c == 0))
                        in_2 = 0;
        }
        return !in_2;
}

