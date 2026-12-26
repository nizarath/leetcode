int bitwiseComplement(int num)
{
        if (num == 0)
                return 1;
        int left_one = -1;
        for (int tmp = num; tmp > 0; tmp /= 2)
                left_one++;
        return ~num & ((1 << left_one) - 1);
}
