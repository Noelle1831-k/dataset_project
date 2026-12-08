#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_task_line(const Task *task, char *out, size_t cap) {
    snprintf(out, cap, "TASK id=%s pri=%d start=%d dur=%d done=%d score=%d",
             task->id, task->pri, task->start, task->dur, task->done, dom_score(task));
}

void met_report(const Registry *reg, char *out, size_t cap) {
    int scores[MAX_TASKS];
    int duration = 0;
    int average = 0;
    int median = 0;
    int p90 = 0;
    int64_t total = 0;
    Counts counts = reg_counters(reg);
    const Task *earliest = NULL;
    const Task *latest = NULL;
    for (int i = 0; i < reg->count; i++) {
        const Task *task = &reg->items[i];
        scores[i] = dom_score(task);
        duration += task->dur;
        if (earliest == NULL || task->start < earliest->start || (task->start == earliest->start && strcmp(task->id, earliest->id) < 0)) earliest = task;
        if (latest == NULL || task->start > latest->start || (task->start == latest->start && strcmp(task->id, latest->id) < 0)) latest = task;
    }
    qsort(scores, (size_t)reg->count, sizeof(int), compare_ints);
    if (counts.total > 0) {
        for (int i = 0; i < counts.total; i++) total += scores[i];
        average = (int)(total / counts.total);
        median = scores[(counts.total - 1) / 2];
        p90 = scores[((counts.total - 1) * 9) / 10];
    }
    snprintf(out, cap, "REPORT count=%d pending=%d done=%d dur_total=%d avg_score=%d median_score=%d p90_score=%d earliest=%s latest=%s",
             counts.total, counts.pending, counts.done, duration, average, median, p90,
             earliest ? earliest->id : "-", latest ? latest->id : "-");
}
