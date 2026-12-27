/* TODO: how to replace recursion with iteration */
struct permute_node {
        char *s;
        struct permute_node *next;
};

static struct permute_node *head;
static int permute_cnt;

static void do_permut(char *s, int i, char *buf, int buf_len)
{
        if (!s[i]) {
                struct permute_node *new = malloc(sizeof(*new));
                buf[buf_len] = 0;
                new->s = strdup(buf);
                new->next = head;
                head = new;
                permute_cnt++;
        } else if (isalpha(s[i])) {
                buf[buf_len] = tolower(s[i]);
                do_permut(s, i+1, buf, buf_len+1);
                buf[buf_len] = toupper(s[i]);
                do_permut(s, i+1, buf, buf_len+1);
        } else {
                buf[buf_len] = s[i];
                do_permut(s, i+1, buf, buf_len+1);
        }
}

char **letterCasePermutation(char *s, int *returnSize)
{
        head = NULL;
        permute_cnt = 0;
        char *buf = malloc(strlen(s) + 1);
        do_permut(s, 0, buf, 0);
        free(buf);
        *returnSize = permute_cnt;
        char **permuts = malloc(*returnSize * sizeof(char *));
        for (int i = 0; i < *returnSize; i++) {
                permuts[i] = head->s;
                struct permute_node *next = head->next;
                free(head);
                head = next;
        }
        return permuts;
}

