#include "common.h"

static const char *sort_metric = "priority";

static int compare_filter(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    bool a_none = a->slot_start < 0;
    bool b_none = b->slot_start < 0;
    if (a_none != b_none) return a_none ? 1 : -1;
    int a_start = a_none ? 0 : a->slot_start;
    int b_start = b_none ? 0 : b->slot_start;
    if (a_start != b_start) return a_start < b_start ? -1 : 1;
    if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    if (a->duration != b->duration) return a->duration > b->duration ? -1 : 1;
    return (a->id > b->id) - (a->id < b->id);
}

static int compare_leader(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (strcmp(sort_metric, "priority") == 0) {
        if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
        if (a->duration != b->duration) return a->duration > b->duration ? -1 : 1;
        if (dom_slack(a) != dom_slack(b)) return dom_slack(a) < dom_slack(b) ? -1 : 1;
    } else if (strcmp(sort_metric, "duration") == 0) {
        if (a->duration != b->duration) return a->duration > b->duration ? -1 : 1;
        if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    } else if (strcmp(sort_metric, "start") == 0) {
        bool a_none = a->slot_start < 0, b_none = b->slot_start < 0;
        if (a_none != b_none) return a_none ? 1 : -1;
        int a_start = a_none ? 0 : a->slot_start;
        int b_start = b_none ? 0 : b->slot_start;
        if (a_start != b_start) return a_start < b_start ? -1 : 1;
        if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    } else {
        if (dom_slack(a) != dom_slack(b)) return dom_slack(a) < dom_slack(b) ? -1 : 1;
        if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    }
    return (a->id > b->id) - (a->id < b->id);
}

void srch_filter(const Task *tasks, int count, const FilterSpec *spec, Task *out, int *out_count) {
    int matched = 0;
    for (int i = 0; i < count; ++i) {
        const Task *task = &tasks[i];
        if (spec->has_category && strcmp(task->category, spec->category) != 0) continue;
        if (spec->has_status && strcmp(task->status, spec->status) != 0) continue;
        if (spec->has_priority && task->priority != spec->priority) continue;
        if (spec->has_priority_min && task->priority < spec->priority_min) continue;
        if (spec->has_priority_max && task->priority > spec->priority_max) continue;
        if (spec->has_window &&
            !dom_overlaps(task->window_start, task->window_end,
                          spec->window_start, spec->window_end)) continue;
        if (spec->has_min_slack && dom_slack(task) < spec->min_slack) continue;
        out[matched++] = *task;
    }
    qsort(out, (size_t)matched, sizeof(Task), compare_filter);
    *out_count = matched;
}

void srch_leaderboard(const Task *tasks, int count, const char *metric, int rank_count,
                      const char *category, const char *status, Task *out, int *out_count) {
    Task selected[REG_MAX_TASKS];
    int chosen = 0;
    for (int i = 0; i < count; ++i) {
        const Task *task = &tasks[i];
        if (category != NULL && strcmp(task->category, category) != 0) continue;
        if (status != NULL && strcmp(task->status, status) != 0) continue;
        selected[chosen++] = *task;
    }
    sort_metric = metric;
    qsort(selected, (size_t)chosen, sizeof(Task), compare_leader);
    if (chosen > rank_count) chosen = rank_count;
    memcpy(out, selected, (size_t)chosen * sizeof(Task));
    *out_count = chosen;
}

int srch_metric_value(const Task *task, const char *metric) {
    if (strcmp(metric, "priority") == 0) return task->priority;
    if (strcmp(metric, "duration") == 0) return task->duration;
    if (strcmp(metric, "start") == 0) return task->slot_start;
    return dom_slack(task);
}
