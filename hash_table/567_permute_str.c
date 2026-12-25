/* substring must be contiguous, it is different from magazine/ransom note task */
/* however, sliding 26 frequency array rebuilt each time: 0..25, 1..26, 2..28 is slow
 * and reaches TLE easily. Instead, the array is not reset to { 0 }, but only character
 * that fell off is subtracted, and new is added */
bool checkInclusion(char *s1, char *s2)
{       
        int freq1[26] = { 0 };
        int freq2[26] = { 0 };
        int len1 = 0;
        for (int i = 0; s1[i]; i++) {
                freq1[s1[i] - 'a']++;
                len1++;
        }
        for (int i = 0; s2[i]; i++) {
                freq2[s2[i] - 'a']++;
                if (i >= len1)
                        freq2[s2[i - len1] - 'a']--;
                if (i >= len1 - 1 && !memcmp(freq1, freq2, sizeof(freq1)))
                        return true;
        }
        return false;
}

