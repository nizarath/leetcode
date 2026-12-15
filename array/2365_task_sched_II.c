/* ----------------- batch sheduler with delay as above ---------- */
struct task {
        int id;                 /* key */
        long long t_next;       /* allowed day to schedule */
        bool in_wait;
        struct task *next, *prev;
        UT_hash_handle hh;
};

static void append(struct task *head, struct task *task)
{
        task->next = head;
        task->prev = head->prev;
        head->prev->next = task;
        head->prev = task;
}

static void task_unlink(struct task *task)
{
        task->next->prev = task->prev;
        task->prev->next = task->next;
}

long long taskSchedulerII(int *tasks, int ntasks, int space)
{
        struct task *map = NULL, *entry = NULL, *tmp = NULL;
        struct task wait_head = { .next = &wait_head, .prev = &wait_head };
        long long time = 0;

        for (int idx = 0; idx < ntasks; time++) {
                while (wait_head.next != &wait_head &&
                                wait_head.next->t_next <= time) {
                        struct task *wake = wait_head.next;
                        task_unlink(wake);
                        wake->in_wait = false;
                }

                int id = tasks[idx];
                HASH_FIND_INT(map, &id, entry);
                if (!entry) {
                        entry = calloc(1, sizeof(*entry));
                        entry->id = id;
                        HASH_ADD_INT(map, id, entry);
                }

                if (!entry->in_wait) {
                        idx++;
                        entry->t_next = time + space + 1;
                        entry->in_wait = true;
                        append(&wait_head, entry);
                } else {
                        time = entry->t_next - 1;
                }
        }
        HASH_ITER(hh, map, entry, tmp) {
                HASH_DEL(map, entry);
                free(entry);
        }
        return time;
}

