static int ev_time(char *ev)
{
        int hr, min;
        sscanf(ev, "%d:%d", &hr, &min);
        return hr*60 + min;
}

/* n1 and n2 are both 2 */
bool haveConflict(char **event1, int n1, char **event2, int n2)
{       
        int start1 = ev_time(event1[0]);
        int end1 = ev_time(event1[1]);
        int start2 = ev_time(event2[0]);
        int end2 = ev_time(event2[1]);
        return  (start2 <= end1 && end2 >= start1) ||
                (start1 <= end2 && end1 >= start2);
}

