#include "app.h"

static int compare_numbers(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long median_duration(Store *st) {
    long long durations[MAX_TASKS];
    int count = 0;
    for (int i = 0; i < st->task_count; i += 1) {
        durations[count] = st->tasks[i].duration;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    qsort(durations, (size_t)count, sizeof(long long), compare_numbers);
    int index = (count - 1) / 2;
    return durations[index];
}

long long mean_priority(Store *st) {
    long long total = 0;
    long long count = 0;
    for (int i = 0; i < st->task_count; i += 1) {
        total += st->tasks[i].priority;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

long long utilisation_bp(long long booked, long long capacity) {
    if (capacity <= 0) {
        return 0;
    }
    return booked * 10000 / capacity;
}

void stats_line(Store *st, char *buffer, size_t capacity) {
    long long scheduled = 0;
    long long pending = 0;
    long long booked = 0;
    long long late = 0;
    for (int i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->start < 0) {
            pending += 1;
            continue;
        }
        scheduled += 1;
        booked += task->duration;
        if (task->start + task->duration > task->deadline) {
            late += 1;
        }
    }
    long long cap = usable_capacity(st);
    long long util = utilisation_bp(booked, cap);
    long long mean_pri = mean_priority(st);
    long long med_dur = median_duration(st);
    snprintf(buffer, capacity,
             "STATS scheduled=%lld pending=%lld booked=%lld capacity=%lld util=%lld mean_pri=%lld med_dur=%lld late=%lld",
             scheduled, pending, booked, cap, util, mean_pri, med_dur, late);
}
