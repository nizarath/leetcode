/* the idea is to normalize email and then add it to DS */

static void normalize(char *email)
{
        int write = 0;
        int i = 0;

        /* local name part */
        for (; email[i] != '@' && email[i] != '+'; i++)
                if (email[i] != '.')
                        email[write++] = email[i];

        char *at = strchr(email + i, '@');
        memmove(email + write, at, strlen(at) + 1);

}

int numUniqueEmails(char **emails, int n)
{
        char *unique[100];
        int count = 0;
        for (int i = 0; i < n; i++) {
                normalize(emails[i]);
                bool seen = false;
                for (int j = 0; j < count; j++)
                        if (!strcmp(unique[j], emails[i])) {
                                seen = true;
                                break;
                        }
                if (!seen)
                        unique[count++] = emails[i];
        }
        return count;
}

