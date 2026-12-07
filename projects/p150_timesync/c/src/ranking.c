// Deterministic multi-key ranking and weighted interval planning.

#include "app.h"

static bool better(const Score *left, const Score *right) {
    if (left->prio != right->prio) {
        return left->prio > right->prio;
    }
    if (left->mins != right->mins) {
        return left->mins > right->mins;
    }
    if (left->count != right->count) {
        return left->count > right->count;
    }
    return false;
}

static int cmp_top(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    if (a->prio != b->prio) {
        return a->prio > b->prio ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->tid != b->tid) {
        return a->tid < b->tid ? -1 : 1;
    }
    return 0;
}

static int cmp_tid(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    if (a->tid != b->tid) {
        return a->tid < b->tid ? -1 : 1;
    }
    return 0;
}

static int cmp_plan(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->tid != b->tid) {
        return a->tid < b->tid ? -1 : 1;
    }
    return 0;
}

int top_k(Store *st, int k, Task *rows) {
    int count = st->count;
    for (int i = 0; i < count; i += 1) {
        rows[i] = st->tasks[i];
    }
    qsort(rows, (size_t)count, sizeof(Task), cmp_top);
    if (k < count) {
        count = k;
    }
    return count;
}

int plan_window(Store *st, int lo, int hi, Task *selected, int *prio, int *count, int *minutes) {
    Task picked[MAX_TASKS];
    int picked_count = 0;
    for (int i = 0; i < st->count; i += 1) {
        const Task *task = &st->tasks[i];
        if (task->start >= lo && task_end(task) <= hi) {
            picked[picked_count] = *task;
            picked_count += 1;
        }
    }
    qsort(picked, (size_t)picked_count, sizeof(Task), cmp_tid);
    int span = hi - lo + 1;
    Score best[DAY_MIN + 1];
    int choice[DAY_MIN + 1];
    best[0].prio = 0;
    best[0].mins = 0;
    best[0].count = 0;
    for (int offset = 0; offset < span; offset += 1) {
        choice[offset] = -1;
    }
    for (int offset = 1; offset < span; offset += 1) {
        int minute = lo + offset;
        Score pick = best[offset - 1];
        int pick_index = -1;
        for (int i = 0; i < picked_count; i += 1) {
            if (task_end(&picked[i]) != minute) {
                continue;
            }
            Score score = best[picked[i].start - lo];
            score.prio += picked[i].prio;
            score.mins -= picked[i].dur;
            score.count -= 1;
            if (better(&score, &pick)) {
                pick = score;
                pick_index = i;
            }
        }
        best[offset] = pick;
        choice[offset] = pick_index;
    }
    int out_count = 0;
    int offset = span - 1;
    while (offset > 0) {
        int index = choice[offset];
        if (index >= 0) {
            selected[out_count] = picked[index];
            out_count += 1;
            offset = picked[index].start - lo;
        } else {
            offset -= 1;
        }
    }
    qsort(selected, (size_t)out_count, sizeof(Task), cmp_plan);
    *prio = best[span - 1].prio;
    *minutes = -best[span - 1].mins;
    *count = -best[span - 1].count;
    return out_count;
}
