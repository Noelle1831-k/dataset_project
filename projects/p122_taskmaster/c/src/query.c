#include "app.h"

bool query_matches(const Task *task, const char *mode) {
    if (strcmp(mode, "ALL") == 0) {
        return true;
    }
    if (strcmp(mode, "PENDING") == 0) {
        return task->status == 0;
    }
    if (strcmp(mode, "SCHEDULED") == 0) {
        return task->status == 1;
    }
    if (strcmp(mode, "DONE") == 0) {
        return task->status == 2;
    }
    if (strcmp(mode, "URGENT") == 0) {
        return task->status != 2 && ranking_pressure(task) <= 100;
    }
    return false;
}

int query_filter(Store *store, const char *mode, Task **out, int capacity) {
    int count = 0;
    int index = 0;
    while (index < store->count && count < capacity) {
        if (query_matches(&store->tasks[index], mode)) {
            out[count] = &store->tasks[index];
            count += 1;
        }
        index += 1;
    }
    return count;
}

int query_list(Store *store, const char *mode, int limit, Task **out) {
    int count = query_filter(store, mode, out, MAX_TASKS);
    ranking_sort_ptrs(out, count);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int count_status(Store *store, int status) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (store->tasks[index].status == status) {
            count += 1;
        }
        index += 1;
    }
    return count;
}
