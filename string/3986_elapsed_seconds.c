static int ev_time(char *ev) 
{
        int hr, min, sec;
        sscanf(ev, "%d:%d:%d", &hr, &min, &sec);
        return hr*3600 + min*60 + sec;
}

int secondsBetweenTimes(char *start_time, char *end_time)
{
        int sec1 = ev_time(start_time);
        int sec2 = ev_time(end_time);
        return abs(sec1 - sec2);
}

