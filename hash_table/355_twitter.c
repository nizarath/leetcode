static int tweet_time;

struct follow;
struct post;
struct user;

#define ADD_AFTER(node, prev_node)   {\
        (node)->next = (prev_node)->next;    \
        (node)->prev = (prev_node);          \
        (prev_node)->next->prev = (node);    \
        (prev_node)->next = (node);          \
}

#define RM(node)        {\
        (node)->prev->next = (node)->next;      \
        (node)->next->prev = (node)->prev;      \
}

struct follow {
        struct user *user;
        struct follow *prev, *next;
};

struct post {
        int time;
        int id;
        struct post *prev, *next;
};

struct user {
        int id;
        struct user *next, *prev;
        struct follow follow_head;
        struct post post_head;
};

typedef struct {
        struct user user_head;
} Twitter;

Twitter *twitterCreate(void)
{
        tweet_time = 0;
        Twitter *tw = malloc(sizeof(*tw));
        tw->user_head.prev = &tw->user_head;
        tw->user_head.next = &tw->user_head;
        return tw;
}

static struct user *find_user(Twitter *tw, int user_id)
{
        struct user *p;
        for (p = tw->user_head.next; p != &tw->user_head; p = p->next)
                if (p->id == user_id)
                        return p;
        return NULL;
}

static struct user *get_or_create_user(Twitter *tw, int user_id)
{
        struct user *up = find_user(tw, user_id);
        if (up)
                return up;
        up = malloc(sizeof(*up));
        up->id = user_id;
        up->follow_head.prev = up->follow_head.next = &up->follow_head;
        up->post_head.prev = up->post_head.next = &up->post_head;
        up->post_head.time = -1;        /* sentinel mark for get feed */
        ADD_AFTER(up, &tw->user_head);
        return up;
}

void twitterPostTweet(Twitter *tw, int user_id, int post_id)
{
        struct user *up = get_or_create_user(tw, user_id);
        /* new post -> head */
        struct post *post = malloc(sizeof(*post));
        post->id = post_id;
        post->time = tweet_time++;
        ADD_AFTER(post, &up->post_head);
}

int *twitterGetNewsFeed(Twitter *tw, int user_id, int *nret)
{
        struct user *up = get_or_create_user(tw, user_id);
        /* count total feeds to merge */
        int k = 1;
        for (struct follow *f = up->follow_head.next;
                        f != &up->follow_head; f = f->next)
                k++;
        /* get head cursors from each feed */
        struct post **cur = malloc(k * sizeof(*cur));
        int idx = 0;
        cur[idx++] = up->post_head.next;
        for (struct follow *f = up->follow_head.next;
                        f != &up->follow_head; f = f->next)
                cur[idx++] = f->user->post_head.next;
        /* extract up to 10 el-s from all k */
        int *res = malloc(10 * sizeof(int));
        int top = 0;
        while (top < 10) { /* if total < 10, break below */
                int best = -1;
                for (int i = 0; i < k; i++)
                        if (cur[i]->time >= 0 &&
                                (best == -1 || cur[i]->time > cur[best]->time))
                                best = i;
                if (best == -1)
                        break;
                res[top++] = cur[best]->id;
                cur[best] = cur[best]->next;
        }
        free(cur);
        *nret = top;
        return res;
}

void twitterFollow(Twitter *tw, int who_id, int whom_id)
{
        if (who_id == whom_id)
                return;
        struct user *who = get_or_create_user(tw, who_id);
        struct user *whom = get_or_create_user(tw, whom_id);
        struct follow *f;
        for (f = who->follow_head.next; f != &who->follow_head; f = f->next)
                if (f->user == whom)
                        return;
        f = malloc(sizeof(*f));
        f->user = whom;
        ADD_AFTER(f, &who->follow_head);
}

void twitterUnfollow(Twitter *tw, int who_id, int whom_id)
{
        if (who_id == whom_id)
                return;
        struct user *who = get_or_create_user(tw, who_id);
        struct user *whom = get_or_create_user(tw, whom_id);
        struct follow *f;
        for (f = who->follow_head.next; f != &who->follow_head; f = f->next)
                if (f->user == whom) {
                        RM(f);
                        free(f);
                        return;
                }
}

void twitterFree(Twitter *tw)
{
        struct user *u, *u_next;
        for (u = tw->user_head.next; u != &tw->user_head; u = u_next) {
                u_next = u->next;
                struct follow *f, *f_next;
                for (f = u->follow_head.next; f != &u->follow_head; f = f_next) {
                        f_next = f->next;
                        RM(f);
                        free(f);
                }
                struct post *p, *p_next;
                for (p = u->post_head.next; p != &u->post_head; p = p_next) {
                        p_next = p->next;
                        RM(p);
                        free(p);
                }
                RM(u);
                free(u);
        }
        free(tw);
}

