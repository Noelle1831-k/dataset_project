#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    if (a->deadline != b->deadline) {
        return a->deadline - b->deadline;
    }
    return a->tid - b->tid;
}

static int gather_ranked(Store *store, Task *pending) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(task_status(&store->tasks[i], store->today), "DONE") != 0) {
            pending[count] = store->tasks[i];
            count += 1;
        }
    }
    qsort(pending, (size_t)count, sizeof(Task), compare_rank);
    return count;
}

void report_top(Store *store, char tokens[][TOKEN_MAX], int token_count,
        Result *result) {
    if (token_count != 1) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long limit = 0;
    if (!parse_bounded(tokens[0], 0, 1000, &limit)) {
        result_add(result, "ERR RANGE");
        return;
    }
    Task pending[MAX_TASKS];
    int count = gather_ranked(store, pending);
    int take = (int)limit < count ? (int)limit : count;
    result_add(result, "TOP %d", take);
    for (int i = 0; i < take; i += 1) {
        Task *task = &pending[i];
        result_add(result, "RANK %d %d %d %d %d %d %s", i + 1, task->tid,
            task->priority, task->deadline, task->effort, task->progress,
            task_status(task, store->today));
    }
}
