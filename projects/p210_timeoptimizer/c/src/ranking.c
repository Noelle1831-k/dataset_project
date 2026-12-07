#include "app.h"

static int rank_better(const Task *left, const Task *right) {
    if (left->prio != right->prio) {
        return left->prio > right->prio;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    return left->id < right->id;
}

int rank_top(const Store *store, int k) {
    int used[CAP_TASKS];
    int total = store->count;
    int limit = k < total ? k : total;
    int pos = 1;
    for (int i = 0; i < total; i += 1) {
        used[i] = 0;
    }
    while (pos <= limit) {
        int best = -1;
        for (int i = 0; i < total; i += 1) {
            if (used[i]) {
                continue;
            }
            if (best < 0 || rank_better(&store->tasks[i], &store->tasks[best])) {
                best = i;
            }
        }
        if (best < 0) {
            break;
        }
        used[best] = 1;
        printf("RANK %d %d %d %d %d\n", pos, store->tasks[best].id,
               store->tasks[best].prio, store->tasks[best].dur,
               store->tasks[best].deadline);
        pos += 1;
    }
    return limit;
}

static int plan_cycle(const Store *store) {
    int indeg[CAP_TASKS];
    int queue[CAP_TASKS];
    int head = 0;
    int tail = 0;
    int visited = 0;
    for (int i = 0; i < store->count; i += 1) {
        indeg[i] = 0;
    }
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->tasks[i];
        for (int d = 0; d < task->ndeps; d += 1) {
            int at = store_index(store, task->deps[d]);
            if (at >= 0) {
                indeg[i] += 1;
            }
        }
    }
    for (int i = 0; i < store->count; i += 1) {
        if (indeg[i] == 0) {
            queue[tail] = i;
            tail += 1;
        }
    }
    while (head < tail) {
        int at = queue[head];
        head += 1;
        visited += 1;
        for (int i = 0; i < store->count; i += 1) {
            const Task *task = &store->tasks[i];
            int touches = 0;
            for (int d = 0; d < task->ndeps; d += 1) {
                if (task->deps[d] == store->tasks[at].id) {
                    touches = 1;
                    break;
                }
            }
            if (!touches) {
                continue;
            }
            indeg[i] -= 1;
            if (indeg[i] == 0) {
                queue[tail] = i;
                tail += 1;
            }
        }
    }
    return visited != store->count;
}

int plan_run(const Store *store, int now, int *makespan, int *late) {
    int finish[CAP_TASKS];
    int done[CAP_TASKS];
    int order[CAP_TASKS];
    int count = store->count;
    int placed = 0;
    int span = 0;
    int late_count = 0;
    if (plan_cycle(store)) {
        return -1;
    }
    for (int i = 0; i < count; i += 1) {
        done[i] = 0;
        finish[i] = 0;
    }
    while (placed < count) {
        int best = -1;
        for (int i = 0; i < count; i += 1) {
            if (done[i]) {
                continue;
            }
            const Task *task = &store->tasks[i];
            int ready = 1;
            for (int d = 0; d < task->ndeps; d += 1) {
                int at = store_index(store, task->deps[d]);
                if (at >= 0 && !done[at]) {
                    ready = 0;
                    break;
                }
            }
            if (!ready) {
                continue;
            }
            if (best < 0 || rank_better(task, &store->tasks[best])) {
                best = i;
            }
        }
        if (best < 0) {
            return -1;
        }
        int start = now;
        const Task *task = &store->tasks[best];
        for (int d = 0; d < task->ndeps; d += 1) {
            int at = store_index(store, task->deps[d]);
            if (at >= 0 && done[at] && finish[at] > start) {
                start = finish[at];
            }
        }
        finish[best] = start + task->dur;
        done[best] = 1;
        order[placed] = best;
        placed += 1;
    }
    for (int i = 0; i < placed; i += 1) {
        int at = order[i];
        const Task *task = &store->tasks[at];
        printf("SCHED %d %d %d\n", task->id, finish[at] - task->dur, finish[at]);
        int elapsed = finish[at] - now;
        if (elapsed > span) {
            span = elapsed;
        }
        if (finish[at] > task->deadline) {
            late_count += 1;
        }
    }
    *makespan = span;
    *late = late_count;
    return placed;
}
