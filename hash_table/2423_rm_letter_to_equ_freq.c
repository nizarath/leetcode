bool equalFrequency(char *word)
{
        int freq[26] = { 0 };
        for (int i = 0; word[i]; i++)
                freq[word[i] - 'a']++;
        for (int i = 0; i < 26; i++) {
                if (freq[i] == 0)
                        continue;
                freq[i]--;
                int val = 0;
                bool equal = true;
                for (int j = 0; j < 26; j++) {
                        if (freq[j] == 0)
                                continue;
                        if (val == 0)
                                val = freq[j];
                        else if (freq[j] != val) {
                                equal = false;
                                break;
                        }
                }
                if (equal)
                        return true;
                freq[i]++;
        }
        return false;
}

