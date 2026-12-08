#include "common.h"

int srch_compare(const void *lhs, const void *rhs) {
    const Task *left = (const Task *)lhs;
    const Task *right = (const Task *)rhs;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->prio != right->prio) {
        return left->prio > right->prio ? -1 : 1;
    }
    if (left->due != right->due) {
        return left->due < right->due ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_sort(Task *tasks, int n) {
    if (n > 1) {
        qsort(tasks, (size_t)n, sizeof(Task), srch_compare);
    }
}

int srch_select(const Task *tasks, int n, const TaskStatus *status,
                const int64_t *prio_min, const int64_t *due_max, Task *out) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        const Task *task = &tasks[i];
        if (status != NULL && task->status != *status) {
            continue;
        }
        if (prio_min != NULL && task->prio < *prio_min) {
            continue;
        }
        if (due_max != NULL && task->due > *due_max) {
            continue;
        }
        out[count] = *task;
        count++;
    }
    srch_sort(out, count);
    return count;
}
