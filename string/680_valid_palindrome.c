static bool is_palindrome(char *s, int l, int r)
{
        for (; l < r; l++, r--)
                if (s[l] != s[r])
                        return false;
        return true;
}        
 
bool validPalindrome(char *s)
{
        for (int l = 0, r = strlen(s) - 1; l < r; l++, r--)
                if (s[l] != s[r])
                        return  is_palindrome(s, l+1, r) ||
                                is_palindrome(s, l, r-1);
        return true;
}

