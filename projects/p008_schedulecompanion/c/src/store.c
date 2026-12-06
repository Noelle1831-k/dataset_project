#include "app.h"

int task_end(const Task *task) {
    if (task->slot <= 0) {
        return 0;
    }
    return task->slot + task->duration;
}

int task_status(const Task *task) {
    if (task->progress >= 100) {
        return 3;
    } else if (task->progress >= 70) {
        return 2;
    } else if (task->progress >= 30) {
        return 1;
    }
    return 0;
}

const char *status_name(int status) {
    if (status == 3) {
        return "done";
    } else if (status == 2) {
        return "progressing";
    } else if (status == 1) {
        return "active";
    }
    return "plan";
}

int store_init(Store *store) {
    store->capacity = MAX_TASKS;
    store->count = 0;
    store->tasks = calloc((size_t)store->capacity, sizeof(Task));
    return store->tasks != NULL;
}

void store_destroy(Store *store) {
    free(store->tasks);
    store->tasks = NULL;
    store->count = 0;
}

int store_find(const Store *store, int id) {
    int i;
    for (i = 0; i < store->count; i++) {
        if (store->tasks[i].id == id) {
            return i;
        }
    }
    return -1;
}

int store_add(Store *store, const Task *task) {
    if (store->count >= store->capacity) {
        return 0;
    }
    store->tasks[store->count] = *task;
    store->count++;
    return 1;
}

int store_remove(Store *store, int id) {
    int index = store_find(store, id);
    int i;
    if (index < 0) {
        return 0;
    }
    for (i = index; i + 1 < store->count; i++) {
        store->tasks[i] = store->tasks[i + 1];
    }
    store->count--;
    return 1;
}

int store_free_slot(const Store *store, int index, int start) {
    int i;
    const Task *task = &store->tasks[index];
    for (i = 0; i < store->count; i++) {
        const Task *other = &store->tasks[i];
        if (i == index || other->slot <= 0) {
            continue;
        }
        if (start < task_end(other) && other->slot < start + task->duration) {
            return start + 1;
        }
    }
    return start;
}

int store_sorted(Store *store, Task **out) {
    int i;
    for (i = 0; i < store->count; i++) {
        out[i] = &store->tasks[i];
    }
    sort_tasks(out, store->count, compare_id);
    return store->count;
}
