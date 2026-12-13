static int days_from_unix(char *date)
{
        int y, m, d;
        sscanf(date, "%d-%d-%d", &y, &m, &d);
        int leap_years = (y - 1)/4 - (y - 1)/100 + (y - 1)/400 - 477;
        int days = (y - 1970) * 365 + leap_years;

        /* now count from the start of this year */
        int days_months[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
                days_months[1]++;
        for (int i = 0; i < m-1; i++)
                days += days_months[i];
        int day = d; 
        days += day-1;
        return days;
}

int daysBetweenDates(char *date1, char *date2)
{
        return abs(days_from_unix(date1) - days_from_unix(date2));
}

