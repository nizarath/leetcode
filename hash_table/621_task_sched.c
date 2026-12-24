/* ------------------ task schedullers ------------------ */

struct task {
        int t_rem;      /* remaining time */
        int t_next;     /* allowed next time to schedule */
        struct task *next, *prev;       /* either waiting or ready */
};

#define NTASKS          26

static void insert_sorted(struct task *head, struct task *task)
{
        struct task *next;
        for (next = head->next; next != head; next = next->next)
                if (next->t_rem <= task->t_rem)
                        break;
        task->next = next;
        task->prev = next->prev;
        next->prev->next = task;
        next->prev = task;
}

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

static bool is_empty(struct task *head)
{
        return head == head->next;
}

int leastInterval(char *task_list, int nslices, int n)
{
        struct task tasks[NTASKS] = { 0 };
        struct task wait_head = { .next = &wait_head, .prev = &wait_head };
        struct task ready_head = { .next = &ready_head, .prev = &ready_head };
        for (int i = 0; i < nslices; i++)
                tasks[task_list[i] - 'A'].t_rem++;
        for (int i = 0; i < NTASKS; i++) {
                if (tasks[i].t_rem == 0)        /* do not add not appearing tasks */
                        continue;
                insert_sorted(&ready_head, &tasks[i]);
        }
        for (int time = 0; ; time++) {
                if (is_empty(&ready_head) && is_empty(&wait_head))
                        return time;
                while (wait_head.next != &wait_head &&
                                wait_head.next->t_next <= time) {
                        struct task *wake = wait_head.next;
                        task_unlink(wake);
                        insert_sorted(&ready_head, wake);
                }
                if (!is_empty(&ready_head)) {
                        struct task *run = ready_head.next;
                        task_unlink(run);
                        if (--run->t_rem > 0) {
                                run->t_next = time + n + 1;
                                append(&wait_head, run);
                        }
                }
        }
        /* cannot be here */
        return -1;
}

