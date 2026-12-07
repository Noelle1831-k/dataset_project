#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

Task *store_find(Store *store, const char *task_id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int order = strcmp(store->items[middle].task_id, task_id);
        if (order == 0) {
            return &store->items[middle];
        }
        if (order < 0) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return NULL;
}

bool store_exists(const Store *store, const char *task_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].task_id, task_id) == 0) {
            return true;
        }
        index += 1;
    }
    return false;
}

bool store_insert(Store *store, const Task *task) {
    int index = 0;
    int move = 0;
    if (store->count >= MAX_TASKS) {
        return false;
    }
    while (index < store->count &&
           strcmp(store->items[index].task_id, task->task_id) < 0) {
        index += 1;
    }
    if (index < store->count &&
        strcmp(store->items[index].task_id, task->task_id) == 0) {
        store->items[index] = *task;
        return true;
    }
    move = store->count;
    while (move > index) {
        store->items[move] = store->items[move - 1];
        move -= 1;
    }
    store->items[index] = *task;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *task_id) {
    int index = 0;
    int move = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].task_id, task_id) == 0) {
            break;
        }
        index += 1;
    }
    if (index >= store->count) {
        return false;
    }
    move = index;
    while (move + 1 < store->count) {
        store->items[move] = store->items[move + 1];
        move += 1;
    }
    store->count -= 1;
    return true;
}

int store_count(const Store *store) {
    return store->count;
}
