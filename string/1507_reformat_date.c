char *reformatDate(char *date)
{
        char *months[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
        char year[5];
        char month[4];
        char day[5];
        sscanf(date, "%s %s %s", day, month, year);
        if (day[0] != 0 && !day[3]) {
                memmove(day + 1, day, 4);
                day[0] = '0';
        }
        day[2] = 0; 
        int m;
        for (int i = 0; i < 12; i++)
                if (!strcmp(month, months[i])) {
                        m = i + 1;
                        break;
                }       
        char *res = malloc(11);
        sprintf(res, "%s-%02d-%s", year, m, day);
        return res;
}

