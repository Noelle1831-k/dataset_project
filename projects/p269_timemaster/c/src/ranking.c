#include "app.h"

bool task_less(const Task *a, const Task *b) {
    if (a->prio != b->prio) {
        return a->prio > b->prio;
    }
    if (a->rem != b->rem) {
        return a->rem < b->rem;
    }
    return strcmp(a->id, b->id) < 0;
}

int order_active(State *st, int *idx, int max) {
    int n = 0;
    for (int i = 0; i < st->count && n < max; i++) {
        if (st->tasks[i].state == ST_ACTIVE) {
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
    return n;
}

void cmd_rank(State *st, int k) {
    int idx[MAX_TASKS];
    int n = order_active(st, idx, MAX_TASKS);
    int limit = k < n ? k : n;
    printf("OK RANK %d\n", limit);
    for (int pos = 1; pos <= limit; pos++) {
        const Task *task = &st->tasks[idx[pos - 1]];
        printf("R %d %s %d %d\n", pos, task->id, task->prio, task->rem);
    }
}
