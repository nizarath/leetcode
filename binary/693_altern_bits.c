bool hasAlternatingBits(int n)
{       
        for (int prev = -1; n > 0; n /= 2) {
                int bit = n % 2;
                if (prev != -1 && prev == bit)
                        return false;
                prev = bit;
        }       
        return true;
}

