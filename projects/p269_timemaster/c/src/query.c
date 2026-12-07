#include "app.h"

void cmd_list(State *st, const char *filter) {
    int idx[MAX_TASKS];
    int n = 0;
    for (int i = 0; i < st->count; i++) {
        if (strcmp(filter, "*") == 0 || strcmp(st->tasks[i].tag, filter) == 0) {
            idx[n] = i;
            n++;
        }
    }
    for (int i = 1; i < n; i++) {
        int key = idx[i];
        int j = i - 1;
        while (j >= 0 && task_less(&st->tasks[key], &st->tasks[idx[j]])) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = key;
    }
    printf("OK LIST %d\n", n);
    for (int i = 0; i < n; i++) {
        const Task *task = &st->tasks[idx[i]];
        printf("TASK %s %d %d %d %s %s\n", task->id, task->prio, task->rem,
               task->deadline, task->tag,
               task->state == ST_ACTIVE ? "ACTIVE"
               : task->state == ST_DONE ? "DONE" : "MISSED");
    }
}

void cmd_state(State *st, const History *hist) {
    printf("OK STATE %d %d %d %d %d %d\n", st->day, st->capacity, st->score,
           st->used, active_count(st), hist->count);
}
