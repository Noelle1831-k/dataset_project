#include "app.h"

static int compare_priority(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    return strcmp(first->id, second->id);
}

static int compare_schedule(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    if (first->slot != second->slot) {
        return first->slot - second->slot;
    }
    return strcmp(first->id, second->id);
}

int filter_tasks(Store *db, int min_priority, Task *out) {
    Task rows[MAX_TASKS];
    int total = all_tasks(db, rows);
    int kept = 0;
    int index = 0;
    while (index < total) {
        if (rows[index].priority >= min_priority) {
            out[kept] = rows[index];
            kept += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)kept, sizeof(Task), compare_priority);
    return kept;
}

void plan_tasks(Store *db, ScheduleItem *items, int *count, int *makespan) {
    Task ordered[MAX_TASKS];
    int total = all_tasks(db, ordered);
    qsort(ordered, (size_t)total, sizeof(Task), compare_schedule);
    int cursor = 0;
    int index = 0;
    while (index < total) {
        int start = cursor > ordered[index].slot ? cursor : ordered[index].slot;
        int end = start + ordered[index].duration;
        snprintf(items[index].id, sizeof(items[index].id), "%s", ordered[index].id);
        items[index].start = start;
        items[index].end = end;
        cursor = end;
        index += 1;
    }
    *count = total;
    *makespan = cursor;
}

int overlapping(const Task *left, const Task *right) {
    int left_end = left->slot + left->duration;
    int right_end = right->slot + right->duration;
    if (left->slot < right_end && right->slot < left_end) {
        return 1;
    }
    return 0;
}

int overlap_pairs(Store *db) {
    Task rows[MAX_TASKS];
    int total = all_tasks(db, rows);
    int pairs = 0;
    int i = 0;
    while (i < total) {
        int j = i + 1;
        while (j < total) {
            if (overlapping(&rows[i], &rows[j])) {
                pairs += 1;
            }
            j += 1;
        }
        i += 1;
    }
    return pairs;
}
