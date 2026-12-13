int dayOfYear(char *date)
{
        int y, m, d;
        sscanf(date, "%d-%d-%d\n", &y, &m, &d);
        int days_months[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
                days_months[1]++;
        int day = d;
        for (int i = 0; i < m-1; i++) 
                day += days_months[i];
        return day;   
}

