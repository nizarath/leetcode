/* returns length of string if string is good or 0 if no */
static int do_good(char *str, char *bag)
{
        int freq_str[26] = { 0 };
        int freq_bag[26] = { 0 };
        int i;
        for (i = 0; str[i]; i++)
                freq_str[str[i] - 'a']++;
        int len = i;
        for (i = 0; bag[i]; i++)
                freq_bag[bag[i] - 'a']++;
        bool is_good = true;
        for (int i = 0; i < 26; i++)
                if (freq_str[i] > freq_bag[i]) {
                        is_good = false;
                        break;
                }
        return is_good ? len : 0;
}

int countCharacters(char **words, int nwords, char *bag)
{
        int sum = 0;
        for (int i = 0; i < nwords; i++)
                sum += do_good(words[i], bag);
        return sum;
}

