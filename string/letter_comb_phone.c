/* TODO: how to replace recursion with iteration + globals issue */
struct comb_node {
        char *s;
        struct comb_node *next;
};

static struct comb_node *head;
static int comb_cnt;
static char *comb_map[] = {
        "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
};

static void do_comb(char *digits_rest, char *buf, int buf_len)
{
        if (!*digits_rest) {
                struct comb_node *new = malloc(sizeof(*new));
                buf[buf_len] = 0;
                new->s = strdup(buf);
                new->next = head;
                head = new;
                comb_cnt++;
                return;
        }
        char *choices = comb_map[*digits_rest - '2'];
        int len = strlen(choices);
        for (int i = 0; i < len; i++) {
                buf[buf_len] = choices[i];
                do_comb(digits_rest + 1, buf, buf_len + 1);
        }
}

char **letterCombinations(char *digits, int *ret_size)
{
        head = NULL;
        comb_cnt = 0;
        char *buf = malloc(strlen(digits) + 1);
        do_comb(digits, buf, 0);
        free(buf);
        *ret_size = comb_cnt;
        char **combs = malloc(*ret_size * sizeof(char *));
        for (int i = 0; i < *ret_size; i++) {
                combs[i] = head->s;
                struct comb_node *next = head->next;
                free(head);
                head = next;
        }
        return combs;
}

