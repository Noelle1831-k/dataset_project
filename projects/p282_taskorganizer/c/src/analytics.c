#include "app.h"

static int compare_int(const void *left, const void *right) {
    int one = *(const int *)left;
    int two = *(const int *)right;
    if (one < two) {
        return -1;
    }
    if (one > two) {
        return 1;
    }
    return 0;
}

int median_value(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    return values[count / 2];
}

void best_task_id(const Store *store, char *out, int cap) {
    Task ordered[MAX_TASKS];
    int total = sorted_tasks(store, ordered, MAX_TASKS);
    if (total == 0) {
        snprintf(out, (size_t)cap, "-");
        return;
    }
    int best = 0;
    int index = 1;
    while (index < total) {
        if (score_of(&ordered[index]) > score_of(&ordered[best])) {
            best = index;
        }
        index += 1;
    }
    snprintf(out, (size_t)cap, "%s", ordered[best].id);
}

void stats_lines(const Store *store, char lines[][MAX_LINE], int *out_count) {
    int total = store->count;
    int open_count = 0;
    int done_count = 0;
    int duration_sum = 0;
    int durations[MAX_TASKS];
    int index = 0;
    while (index < total) {
        const Task *task = &store->tasks[index];
        durations[index] = task->dur;
        duration_sum += task->dur;
        if (strcmp(status_of(task), "done") == 0) {
            done_count += 1;
        } else {
            open_count += 1;
        }
        index += 1;
    }
    int average = total > 0 ? duration_sum / total : 0;
    int median = median_value(durations, total);
    char top[20];
    best_task_id(store, top, 20);
    snprintf(lines[0], MAX_LINE, "total %d", total);
    snprintf(lines[1], MAX_LINE, "open %d", open_count);
    snprintf(lines[2], MAX_LINE, "done %d", done_count);
    snprintf(lines[3], MAX_LINE, "dur %d", duration_sum);
    snprintf(lines[4], MAX_LINE, "avg %d", average);
    snprintf(lines[5], MAX_LINE, "median %d", median);
    snprintf(lines[6], MAX_LINE, "top %s", top);
    *out_count = 7;
}
