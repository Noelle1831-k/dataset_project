#include "app.h"

static int cmp_fixed(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->tid < b->tid) {
        return -1;
    }
    if (a->tid > b->tid) {
        return 1;
    }
    return 0;
}

static int cmp_flex(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->prio != b->prio) {
        return b->prio - a->prio;
    }
    if (a->dur != b->dur) {
        return b->dur - a->dur;
    }
    if (a->tid < b->tid) {
        return -1;
    }
    if (a->tid > b->tid) {
        return 1;
    }
    return 0;
}

int rank_candidates(Store *store, Task *queue) {
    Task fixed[MAX_TASKS];
    Task flex[MAX_TASKS];
    int fixed_count = 0;
    int flex_count = 0;
    int i = 0;
    while (i < store->count) {
        Task task = store->tasks[i];
        if (task.fixed == 1) {
            fixed[fixed_count] = task;
            fixed_count += 1;
        } else {
            flex[flex_count] = task;
            flex_count += 1;
        }
        i += 1;
    }
    qsort(fixed, (size_t)fixed_count, sizeof(Task), cmp_fixed);
    qsort(flex, (size_t)flex_count, sizeof(Task), cmp_flex);
    int total = 0;
    for (i = 0; i < fixed_count; i++) {
        queue[total] = fixed[i];
        total += 1;
    }
    for (i = 0; i < flex_count; i++) {
        queue[total] = flex[i];
        total += 1;
    }
    return total;
}

int fits(int work, int used, int brk, int dur, int placed_count) {
    int cost = placed_count == 0 ? dur : brk + dur;
    return used + cost <= work;
}

void render_plan(Store *store, Lines *out) {
    Task queue[MAX_TASKS];
    int total = rank_candidates(store, queue);
    int placed_ids[MAX_TASKS];
    int placed_starts[MAX_TASKS];
    int placed_ends[MAX_TASKS];
    int placed = 0;
    int used = 0;
    int i = 0;
    while (i < total) {
        Task task = queue[i];
        if (fits(store->work, used, store->brk, task.dur, placed)) {
            int start = used;
            if (placed > 0) {
                start += store->brk;
            }
            int end = start + task.dur;
            placed_ids[placed] = task.tid;
            placed_starts[placed] = start;
            placed_ends[placed] = end;
            placed += 1;
            used = end;
        }
        i += 1;
    }
    int left = store->work - used;
    if (left < 0) {
        left = 0;
    }
    lines_addf(out, "PLAN %d %d %d", placed, used, left);
    i = 0;
    while (i < placed) {
        lines_addf(out, "S %d %d %d", placed_ids[i], placed_starts[i], placed_ends[i]);
        i += 1;
    }
}

int top_k(Store *store, int k, Task *picked) {
    Task queue[MAX_TASKS];
    int total = rank_candidates(store, queue);
    int limit = k;
    if (limit > total) {
        limit = total;
    }
    int i = 0;
    while (i < limit) {
        picked[i] = queue[i];
        i += 1;
    }
    return limit;
}
