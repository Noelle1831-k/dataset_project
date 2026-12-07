#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(Store *store, char **parts, int nparts) {
    int pending = 0;
    int active = 0;
    int done = 0;
    int total_duration = 0;
    int done_duration = 0;
    int priority_sum = 0;
    int priority_max = 0;
    int earliest = 0;
    bool has_earliest = false;
    int durations[MAX_TASKS];
    int index = 0;
    int average = 0;
    int completion = 0;
    int median = 0;
    int remaining = 0;
    if (nparts != 1) {
        printf("ERR ARGS\n");
        return;
    }
    (void)parts;
    while (index < store->count) {
        Task *task = &store->items[index];
        if (task->progress <= 0) {
            pending += 1;
        } else if (task->progress >= 100) {
            done += 1;
        } else {
            active += 1;
        }
        total_duration += task->duration;
        if (task->progress >= 100) {
            done_duration += task->duration;
        }
        priority_sum += task->priority;
        if (task->priority > priority_max) {
            priority_max = task->priority;
        }
        durations[index] = task->duration;
        if (task->progress < 100) {
            if (!has_earliest || task->deadline < earliest) {
                earliest = task->deadline;
                has_earliest = true;
            }
        }
        index += 1;
    }
    average = store->count == 0 ? 0 : priority_sum / store->count;
    completion = store->count == 0 ? 0 : done * 10000 / store->count;
    qsort(durations, (size_t)store->count, sizeof(int), compare_int);
    if (store->count > 0) {
        median = durations[(store->count - 1) / 2];
    }
    remaining = total_duration - done_duration;
    printf("STATS %d %d %d %d\n", store->count, pending, active, done);
    printf("PRIORITY %d %d %d\n", priority_sum, average, priority_max);
    printf("DURATION %d %d %d\n", total_duration, done_duration, remaining);
    printf("COMPLETION %d\n", completion);
    printf("MEDIAN %d\n", median);
    printf("EARLIEST %d\n", earliest);
}
