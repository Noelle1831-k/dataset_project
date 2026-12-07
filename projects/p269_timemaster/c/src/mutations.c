#include "app.h"

static void simulate_day(State *st, int *alloc_out, int *done_out, int *gain_out) {
    int idx[MAX_TASKS];
    int n = order_active(st, idx, MAX_TASKS);
    int avail = st->capacity;
    int alloc = 0;
    int done = 0;
    int gain = 0;
    int head = 0;
    while (avail > 0 && head < n) {
        Task *task = &st->tasks[idx[head]];
        int take = task->rem < avail ? task->rem : avail;
        task->rem -= take;
        task->spent += take;
        gain += take * task->prio;
        avail -= take;
        alloc += take;
        if (task->rem == 0) {
            task->state = ST_DONE;
            done++;
            gain += 200;
            head++;
        }
    }
    *alloc_out = alloc;
    *done_out = done;
    *gain_out = gain;
}

void cmd_add(State *st, History *hist, char *args[], int argc) {
    int prio = 0;
    int minutes = 0;
    int deadline = 0;
    if (argc != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_int(args[1], 1, 5, &prio)) {
        printf("ERR PRIO\n");
        return;
    }
    if (!parse_int(args[2], 1, 1440, &minutes)) {
        printf("ERR MINUTES\n");
        return;
    }
    if (!parse_int(args[3], 1, 365, &deadline)) {
        printf("ERR DEADLINE\n");
        return;
    }
    if (!is_tag(args[4])) {
        printf("ERR TAG\n");
        return;
    }
    if (find_task(st, args[0]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (st->count >= MAX_TASKS) {
        printf("ERR FULL\n");
        return;
    }
    history_push(hist, st, "ADD");
    task_make(&st->tasks[st->count], args[0], prio, minutes, deadline, args[4]);
    st->count++;
    printf("OK ADD %s\n", args[0]);
}

void cmd_update(State *st, History *hist, char *args[], int argc) {
    int prio = 0;
    int minutes = 0;
    int deadline = 0;
    if (argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_int(args[1], 1, 5, &prio)) {
        printf("ERR PRIO\n");
        return;
    }
    if (!parse_int(args[2], 1, 1440, &minutes)) {
        printf("ERR MINUTES\n");
        return;
    }
    if (!parse_int(args[3], 1, 365, &deadline)) {
        printf("ERR DEADLINE\n");
        return;
    }
    Task *task = find_task(st, args[0]);
    if (task == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(hist, st, "UPDATE");
    task->prio = prio;
    task->minutes = minutes;
    task->deadline = deadline;
    task->spent = 0;
    task->rem = minutes;
    task->state = ST_ACTIVE;
    printf("OK UPDATE %s\n", args[0]);
}

void cmd_del(State *st, History *hist, char *args[], int argc) {
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    int index = -1;
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->tasks[i].id, args[0]) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(hist, st, "DEL");
    for (int i = index + 1; i < st->count; i++) {
        st->tasks[i - 1] = st->tasks[i];
    }
    st->count--;
    printf("OK DEL %s\n", args[0]);
}

void cmd_step(State *st, History *hist, char *args[], int argc) {
    int days = 0;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(args[0], 1, 365, &days)) {
        printf("ERR DAYS\n");
        return;
    }
    history_push(hist, st, "STEP");
    int total_alloc = 0;
    int total_done = 0;
    int total_late = 0;
    for (int d = 0; d < days; d++) {
        int alloc = 0;
        int done = 0;
        int gain = 0;
        simulate_day(st, &alloc, &done, &gain);
        total_alloc += alloc;
        total_done += done;
        for (int i = 0; i < st->count; i++) {
            if (st->tasks[i].state == ST_ACTIVE &&
                st->tasks[i].deadline <= st->day) {
                st->tasks[i].state = ST_MISSED;
                total_late++;
                gain -= 300;
            }
        }
        st->score += gain;
        st->used = alloc;
        st->day++;
    }
    printf("OK STEP %d %d %d %d %d\n", days, total_alloc, total_done, total_late,
           st->score);
}
