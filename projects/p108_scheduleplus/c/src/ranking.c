#include "app.h"

int task_score(const Task *task) {
    return task->priority * 1000 + (1440 - task->start);
}

static int cmp_rank(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    int sa = task_score(a);
    int sb = task_score(b);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int cmp_plan(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    int ea = end_of(a);
    int eb = end_of(b);
    if (ea != eb) {
        return ea < eb ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_topk(const TaskStore *store, int k, Task *rows, int max_rows) {
    int count = 0;
    int i = 0;
    while (i < store->count && count < max_rows) {
        rows[count] = store->tasks[i];
        count += 1;
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Task), cmp_rank);
    if (k < count) {
        count = k;
    }
    return count;
}

void plan_window(const TaskStore *store, int start, int end, PlanResult *result) {
    result->total = 0;
    result->chosen_count = 0;
    int capacity = store->count;
    if (capacity <= 0) {
        return;
    }
    Task *picks = (Task *)malloc(sizeof(Task) * (size_t)capacity);
    int *prev = (int *)malloc(sizeof(int) * (size_t)capacity);
    int *best_prio = (int *)malloc(sizeof(int) * (size_t)(capacity + 1));
    int *best_dur = (int *)malloc(sizeof(int) * (size_t)(capacity + 1));
    char *take = (char *)calloc((size_t)(capacity + 1), sizeof(char));
    if (picks == NULL || prev == NULL || best_prio == NULL || best_dur == NULL || take == NULL) {
        free(picks);
        free(prev);
        free(best_prio);
        free(best_dur);
        free(take);
        return;
    }
    int n = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        if (task->start >= start && end_of(task) <= end) {
            picks[n] = *task;
            n += 1;
        }
        i += 1;
    }
    qsort(picks, (size_t)n, sizeof(Task), cmp_plan);
    best_prio[0] = 0;
    best_dur[0] = 0;
    i = 0;
    while (i < n) {
        int p = i - 1;
        while (p >= 0) {
            if (end_of(&picks[p]) <= picks[i].start) {
                break;
            }
            p -= 1;
        }
        prev[i] = p;
        int skip_prio = best_prio[i];
        int skip_dur = best_dur[i];
        int cand_prio = best_prio[p + 1] + picks[i].priority;
        int cand_dur = best_dur[p + 1] + picks[i].duration;
        if (cand_prio > skip_prio || (cand_prio == skip_prio && cand_dur < skip_dur)) {
            best_prio[i + 1] = cand_prio;
            best_dur[i + 1] = cand_dur;
            take[i + 1] = 1;
        } else {
            best_prio[i + 1] = skip_prio;
            best_dur[i + 1] = skip_dur;
        }
        i += 1;
    }
    result->total = best_prio[n];
    int at = n;
    while (at > 0) {
        if (take[at]) {
            if (result->chosen_count < MAX_TASKS) {
                result->chosen[result->chosen_count] = picks[at - 1];
                result->chosen_count += 1;
            }
            at = prev[at - 1] + 1;
        } else {
            at -= 1;
        }
    }
    qsort(result->chosen, (size_t)result->chosen_count, sizeof(Task), cmp_plan);
    free(picks);
    free(prev);
    free(best_prio);
    free(best_dur);
    free(take);
}
