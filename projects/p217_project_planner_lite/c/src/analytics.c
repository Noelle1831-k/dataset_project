#include "app.h"

static int compare_effort(const void *left, const void *right) {
    const int *a = (const int *)left;
    const int *b = (const int *)right;
    return *a - *b;
}

static int median_effort(int *efforts, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(efforts, (size_t)count, sizeof(int), compare_effort);
    int middle = count / 2;
    if (count % 2 == 1) {
        return efforts[middle];
    }
    return (efforts[middle - 1] + efforts[middle]) / 2;
}

void report_stats(Store *store, Result *result) {
    int done = 0;
    int open_count = 0;
    int overdue = 0;
    int on_time = 0;
    long long effort_sum = 0;
    long long progress_sum = 0;
    long long priority_sum = 0;
    int efforts[MAX_TASKS];
    int effort_count = 0;
    for (int i = 0; i < store->count; i += 1) {
        Task *task = &store->tasks[i];
        const char *status = task_status(task, store->today);
        if (strcmp(status, "DONE") == 0) {
            done += 1;
            if (task->done_day <= task->deadline) {
                on_time += 1;
            }
        } else if (strcmp(status, "OPEN") == 0) {
            open_count += 1;
        } else {
            overdue += 1;
        }
        effort_sum += task->effort;
        progress_sum += task->progress;
        priority_sum += task->priority;
        efforts[effort_count] = task->effort;
        effort_count += 1;
    }
    long long completion = 0;
    if (store->count != 0 && effort_sum != 0) {
        completion = (progress_sum * 10000) / effort_sum;
    }
    int med = median_effort(efforts, effort_count);
    long long score = (long long)done * 500 + (long long)on_time * 300 +
        priority_sum * 10 - (long long)overdue * 200;
    result_add(result, "STATS %d %d %d %d %lld %lld %lld %d %lld",
        store->count, open_count, done, overdue, effort_sum, progress_sum,
        completion, med, score);
}
