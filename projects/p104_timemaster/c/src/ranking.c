#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    if (first->duration != second->duration) {
        return second->duration - first->duration;
    }
    return strcmp(first->id, second->id);
}

int top_k(Store *db, int limit, Task *out) {
    Task ordered[MAX_TASKS];
    int total = all_tasks(db, ordered);
    qsort(ordered, (size_t)total, sizeof(Task), compare_rank);
    int picked = 0;
    int index = 0;
    while (index < total && index < limit) {
        out[picked] = ordered[index];
        picked += 1;
        index += 1;
    }
    return picked;
}
