#include "app.h"

Task *task_create(long long ident, const char *title, int priority,
                  int start, int duration, const char *tag) {
    Task *task = (Task *)malloc(sizeof(Task));
    if (task == NULL) {
        return NULL;
    }
    task->ident = ident;
    strncpy(task->title, title, 32);
    task->title[32] = '\0';
    task->priority = priority;
    task->start = start;
    task->duration = duration;
    strncpy(task->tag, tag, 32);
    task->tag[32] = '\0';
    return task;
}

Task *task_clone(const Task *source) {
    Task *copy = (Task *)malloc(sizeof(Task));
    if (copy == NULL || source == NULL) {
        free(copy);
        return NULL;
    }
    *copy = *source;
    return copy;
}

void task_free(Task *task) {
    free(task);
}

void store_init(Store *store) {
    store->count = 0;
}

bool store_has(Store *store, long long ident) {
    return store_get(store, ident) != NULL;
}

Task *store_get(Store *store, long long ident) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == ident) {
            return store->items[index];
        }
    }
    return NULL;
}

bool store_insert(Store *store, Task *task) {
    if (store->count >= STORE_CAP) {
        return false;
    }
    store->items[store->count] = task;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, long long ident) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == ident) {
            task_free(store->items[index]);
            store->count -= 1;
            store->items[index] = store->items[store->count];
            return true;
        }
    }
    return false;
}

void store_replace(Store *store, Task *task) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == task->ident) {
            task_free(store->items[index]);
            store->items[index] = task;
            return;
        }
    }
    store_insert(store, task);
}
