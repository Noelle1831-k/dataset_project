#include "app.h"

static int analytics_median(int *values, int count) {
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void analytics_stats(const Store *store) {
    int durations[CAP_TASKS];
    int count = store->count;
    int total = 0;
    int dep_total = 0;
    int dur_max = 0;
    int dur_min = 0;
    int prio_max = 0;
    int deadline_min = 0;
    int mean = 0;
    int median = 0;
    if (count == 0) {
        printf("STATS count=0 total=0 mean=0 median=0 dur_max=0 dur_min=0 "
               "prio_max=0 deadline_min=0 deps=0\n");
        return;
    }
    dur_min = store->tasks[0].dur;
    deadline_min = store->tasks[0].deadline;
    for (int i = 0; i < count; i += 1) {
        const Task *task = &store->tasks[i];
        total += task->dur;
        durations[i] = task->dur;
        dep_total += task->ndeps;
        if (task->dur > dur_max) {
            dur_max = task->dur;
        }
        if (task->dur < dur_min) {
            dur_min = task->dur;
        }
        if (task->prio > prio_max) {
            prio_max = task->prio;
        }
        if (task->deadline < deadline_min) {
            deadline_min = task->deadline;
        }
    }
    for (int i = 1; i < count; i += 1) {
        int key = durations[i];
        int j = i - 1;
        while (j >= 0 && durations[j] > key) {
            durations[j + 1] = durations[j];
            j -= 1;
        }
        durations[j + 1] = key;
    }
    mean = total / count;
    median = analytics_median(durations, count);
    printf("STATS count=%d total=%d mean=%d median=%d dur_max=%d dur_min=%d "
           "prio_max=%d deadline_min=%d deps=%d\n",
           count, total, mean, median, dur_max, dur_min, prio_max,
           deadline_min, dep_total);
}
