#include "app.h"

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static int median_of(int *durations, int n) {
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return durations[n / 2];
    }
    int left = durations[n / 2 - 1];
    int right = durations[n / 2];
    return (left + right) / 2;
}

static void busiest_slot(Task *tasks, int total, int *best_slot, int *best_freq) {
    int slots[MAX_TASKS];
    int index = 0;
    while (index < total) {
        slots[index] = tasks[index].slot;
        index += 1;
    }
    qsort(slots, (size_t)total, sizeof(int), compare_int);
    *best_slot = -1;
    *best_freq = 0;
    index = 0;
    while (index < total) {
        int slot = slots[index];
        int run = 0;
        while (index < total && slots[index] == slot) {
            run += 1;
            index += 1;
        }
        if (run > *best_freq) {
            *best_freq = run;
            *best_slot = slot;
        }
    }
}

void stats_lines(Store *db, char lines[][LINE_CAP], int *count) {
    Task tasks[MAX_TASKS];
    int total_tasks = all_tasks(db, tasks);
    int total = 0;
    int index = 0;
    while (index < total_tasks) {
        total += tasks[index].duration;
        index += 1;
    }
    int line = 0;
    snprintf(lines[line], LINE_CAP, "STATS %d", total_tasks);
    line += 1;
    snprintf(lines[line], LINE_CAP, "TOTAL %d", total);
    line += 1;
    int mean = 0;
    if (total_tasks > 0) {
        mean = total / total_tasks;
    }
    snprintf(lines[line], LINE_CAP, "MEAN %d", mean);
    line += 1;
    int durations[MAX_TASKS];
    index = 0;
    while (index < total_tasks) {
        durations[index] = tasks[index].duration;
        index += 1;
    }
    qsort(durations, (size_t)total_tasks, sizeof(int), compare_int);
    snprintf(lines[line], LINE_CAP, "MEDIAN %d", median_of(durations, total_tasks));
    line += 1;
    int spread = 0;
    if (total_tasks > 0) {
        spread = durations[total_tasks - 1] - durations[0];
    }
    snprintf(lines[line], LINE_CAP, "SPREAD %d", spread);
    line += 1;
    int best_slot = -1;
    int best_freq = 0;
    busiest_slot(tasks, total_tasks, &best_slot, &best_freq);
    snprintf(lines[line], LINE_CAP, "BUSIEST %d %d", best_slot, best_freq);
    line += 1;
    snprintf(lines[line], LINE_CAP, "OVERLAP %d", overlap_pairs(db));
    line += 1;
    snprintf(lines[line], LINE_CAP, "LOAD %d", total * 10000 / DAY_MINUTES);
    line += 1;
    int counts[5] = {0, 0, 0, 0, 0};
    index = 0;
    while (index < total_tasks) {
        int level = tasks[index].priority;
        if (level >= 1 && level <= 5) {
            counts[level - 1] += 1;
        }
        index += 1;
    }
    snprintf(lines[line], LINE_CAP, "PRIORITY %d %d %d %d %d", counts[0], counts[1], counts[2], counts[3], counts[4]);
    line += 1;
    *count = line;
}
