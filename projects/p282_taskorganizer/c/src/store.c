#include "app.h"

const char *status_of(const Task *task) {
    if (task->progress >= 100) {
        return "done";
    }
    return "open";
}

Task *find_task(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tasks[index].id, id) == 0) {
            return &store->tasks[index];
        }
        index += 1;
    }
    return NULL;
}

const Task *find_task_const(const Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tasks[index].id, id) == 0) {
            return &store->tasks[index];
        }
        index += 1;
    }
    return NULL;
}

bool insert_task(Store *store, const Task *task) {
    if (store->count >= MAX_TASKS) {
        return false;
    }
    if (find_task(store, task->id) != NULL) {
        return false;
    }
    store->tasks[store->count] = *task;
    store->count += 1;
    return true;
}

bool remove_task(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tasks[index].id, id) == 0) {
            int shift = index;
            while (shift + 1 < store->count) {
                store->tasks[shift] = store->tasks[shift + 1];
                shift += 1;
            }
            store->count -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

bool replace_task(Store *store, const char *id, const Task *task) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tasks[index].id, id) == 0) {
            store->tasks[index] = *task;
            return true;
        }
        index += 1;
    }
    return false;
}

static int compare_task_id(const void *left, const void *right) {
    const Task *one = (const Task *)left;
    const Task *two = (const Task *)right;
    return strcmp(one->id, two->id);
}

int sorted_tasks(const Store *store, Task *out, int cap) {
    int count = store->count;
    if (count > cap) {
        count = cap;
    }
    int index = 0;
    while (index < count) {
        out[index] = store->tasks[index];
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Task), compare_task_id);
    return count;
}
