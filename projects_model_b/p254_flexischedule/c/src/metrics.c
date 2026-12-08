#include "common.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int percentile(const int *values, int count, int numerator, int denominator) {
    int rank = (numerator * count + denominator - 1) / denominator;
    if (rank < 1) rank = 1;
    int index = rank - 1;
    if (index >= count) index = count - 1;
    return values[index];
}

void met_render_task(const Task *task, char *out, size_t capacity) {
    char slot[32];
    if (task->slot_start < 0) {
        strcpy(slot, "NONE");
    } else {
        snprintf(slot, sizeof(slot), "%d-%d", task->slot_start, dom_slot_end(task));
    }
    snprintf(out, capacity,
             "TASK id=%d title=%s priority=%d duration=%d category=%s status=%s slot=%s slack=%d",
             task->id, task->title, task->priority, task->duration, task->category,
             task->status, slot, dom_slack(task));
}

void met_render_rank(int position, const Task *task, const char *metric, int value,
                     char *out, size_t capacity) {
    snprintf(out, capacity, "RANK pos=%d id=%d title=%s metric=%s value=%d",
             position, task->id, task->title, metric, value);
}

void met_report(const Task *tasks, int count, char *out, size_t capacity) {
    int active = 0, priority_sum = 0, occupied = 0;
    int durations[REG_MAX_TASKS];
    int starts[REG_MAX_TASKS];
    int start_count = 0;
    for (int i = 0; i < count; ++i) {
        priority_sum += tasks[i].priority;
        durations[i] = tasks[i].duration;
        if (strcmp(tasks[i].status, "ACTIVE") == 0) {
            ++active;
            occupied += tasks[i].duration;
            if (tasks[i].slot_start >= 0) starts[start_count++] = tasks[i].slot_start;
        }
    }
    qsort(durations, (size_t)count, sizeof(int), compare_int);
    int util_bp = occupied * 10000 / 1440;
    int avg_bp = count > 0 ? priority_sum * 2000 / count : 0;
    int median = count > 0 ? durations[(count - 1) / 2] : 0;
    int p90 = count > 0 ? percentile(durations, count, 9, 10) : 0;
    int earliest = -1, latest = -1;
    for (int i = 0; i < start_count; ++i) {
        if (earliest < 0 || starts[i] < earliest) earliest = starts[i];
        if (latest < 0 || starts[i] > latest) latest = starts[i];
    }
    char early[16], late[16];
    if (earliest < 0) strcpy(early, "NONE"); else snprintf(early, sizeof(early), "%d", earliest);
    if (latest < 0) strcpy(late, "NONE"); else snprintf(late, sizeof(late), "%d", latest);
    snprintf(out, capacity,
             "REPORT total=%d active=%d done=%d util_bp=%d avg_priority_bp=%d "
             "median_duration=%d p90_duration=%d earliest=%s latest=%s",
             count, active, count - active, util_bp, avg_bp, median, p90, early, late);
}
