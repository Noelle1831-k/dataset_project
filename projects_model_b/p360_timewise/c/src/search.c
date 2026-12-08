#include "common.h"

static bool srch_matches(const Task *task, const char *status, int low, int high) {
    if (strcmp(status, "ALL") != 0 && strcmp(dom_status(task), status) != 0) return false;
    return task->priority >= low && task->priority <= high;
}

static int srch_compare(const void *left, const void *right) {
    const Task *first = *(const Task *const *)left;
    const Task *second = *(const Task *const *)right;
    if (first->priority != second->priority) return second->priority - first->priority;
    int64_t progress_a = dom_progress(first);
    int64_t progress_b = dom_progress(second);
    if (progress_a != progress_b) return progress_a < progress_b ? 1 : -1;
    return strcmp(first->id, second->id);
}

int srch_filter(const TaskRegistry *registry, const char *status, int low, int high,
                int limit, const Task *selected[], int capacity) {
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Task *task = &registry->tasks[index];
        if (!srch_matches(task, status, low, high)) continue;
        if (count < capacity) selected[count] = task;
        ++count;
    }
    if (count > capacity) count = capacity;
    qsort(selected, (size_t)count, sizeof(const Task *), srch_compare);
    if (count > limit) count = limit;
    return count;
}
