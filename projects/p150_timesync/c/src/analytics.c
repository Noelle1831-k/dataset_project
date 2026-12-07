// Integer aggregate statistics and report line formatting.

#include "app.h"

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_minutes(int *durations, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(durations, (size_t)n, sizeof(int), cmp_int);
    int mid = n / 2;
    if (n % 2 == 1) {
        return durations[mid];
    }
    return (durations[mid - 1] + durations[mid]) / 2;
}

int conflicted_tasks(Store *st) {
    int count = 0;
    for (int i = 0; i < st->count; i += 1) {
        const Task *task = &st->tasks[i];
        if (store_overlaps(st, task->start, task->dur, task->tid)) {
            count += 1;
        }
    }
    return count;
}

void stats_report(Store *st) {
    int count = st->count;
    int durations[MAX_TASKS];
    int total = 0;
    for (int i = 0; i < st->count; i += 1) {
        durations[i] = st->tasks[i].dur;
        total += st->tasks[i].dur;
    }
    int mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    int median = median_minutes(durations, count);
    int util = total * 10000 / DAY_MIN;
    int hist[6] = {0, 0, 0, 0, 0, 0};
    for (int i = 0; i < st->count; i += 1) {
        hist[st->tasks[i].prio] += 1;
    }
    printf("STATS %d %d %d %d %d %d %d", count, total, mean, median, util, conflicted_tasks(st),
           store_free_minutes(st));
    for (int i = 0; i < 6; i += 1) {
        printf(" %d", hist[i]);
    }
    printf("\n");
}
