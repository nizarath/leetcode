int romanToInt(char *s)
{
	/* takes more stack mem than switch, but less code mem and faster */
	int dec[] = { 
		['I'] = 1, ['V'] = 5, ['X'] = 10, ['L'] = 50, 
		['C'] = 100, ['D'] = 500, ['M'] = 1000 
	};
        int n = 0;
        for (int i = 0; s[i]; i++) {
                int val = dec[s[i]];
                int next = dec[s[i+1]];
                if (val < next)
                        n -= val;
                else
                        n += val;
        }
        return n;
}
