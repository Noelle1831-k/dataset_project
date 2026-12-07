#include "app.h"

Task *find_task(Store *db, int id) {
    for (int index = 0; index < db->count; index++) {
        if (db->items[index].id == id) {
            return &db->items[index];
        }
    }
    return NULL;
}

int has_task(Store *db, int id) {
    return find_task(db, id) != NULL;
}

int insert_task(Store *db, const Task *task) {
    if (db->count >= MAX_TASKS) {
        return 0;
    }
    if (has_task(db, task->id)) {
        return 0;
    }
    db->items[db->count] = *task;
    db->count += 1;
    return 1;
}

int remove_task(Store *db, int id, Task *out) {
    int slot = -1;
    for (int index = 0; index < db->count; index++) {
        if (db->items[index].id == id) {
            slot = index;
            break;
        }
    }
    if (slot < 0) {
        return 0;
    }
    *out = db->items[slot];
    for (int index = slot; index + 1 < db->count; index++) {
        db->items[index] = db->items[index + 1];
    }
    db->count -= 1;
    return 1;
}

int replace_task(Store *db, const Task *task) {
    Task *current = find_task(db, task->id);
    if (current == NULL) {
        return 0;
    }
    *current = *task;
    return 1;
}

int sort_ids(Store *db, int *ids) {
    for (int index = 0; index < db->count; index++) {
        ids[index] = db->items[index].id;
    }
    for (int outer = 1; outer < db->count; outer++) {
        int key = ids[outer];
        int inner = outer - 1;
        while (inner >= 0 && ids[inner] > key) {
            ids[inner + 1] = ids[inner];
            inner--;
        }
        ids[inner + 1] = key;
    }
    return db->count;
}
