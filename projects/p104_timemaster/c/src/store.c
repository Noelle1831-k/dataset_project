#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    return strcmp(first->id, second->id);
}

void store_init(Store *db) {
    db->count = 0;
    db->history_len = 0;
    db->seq = 0;
}

int task_count(Store *db) {
    return db->count;
}

Task *find_task(Store *db, const char *id) {
    int index = 0;
    while (index < db->count) {
        if (strcmp(db->tasks[index].id, id) == 0) {
            return &db->tasks[index];
        }
        index += 1;
    }
    return NULL;
}

void make_task(Task *task, const char *id, const char *name, int priority, int duration, int slot) {
    snprintf(task->id, sizeof(task->id), "%s", id);
    snprintf(task->name, sizeof(task->name), "%s", name);
    task->priority = priority;
    task->duration = duration;
    task->slot = slot;
}

int insert_task(Store *db, const Task *task) {
    if (db->count >= MAX_TASKS) {
        return 0;
    }
    db->tasks[db->count] = *task;
    db->count += 1;
    db->seq += 1;
    return 1;
}

int remove_task(Store *db, const char *id) {
    int index = 0;
    while (index < db->count) {
        if (strcmp(db->tasks[index].id, id) == 0) {
            int cursor = index;
            while (cursor + 1 < db->count) {
                db->tasks[cursor] = db->tasks[cursor + 1];
                cursor += 1;
            }
            db->count -= 1;
            db->seq += 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int all_tasks(Store *db, Task *out) {
    int index = 0;
    while (index < db->count) {
        out[index] = db->tasks[index];
        index += 1;
    }
    qsort(out, (size_t)db->count, sizeof(Task), compare_id);
    return db->count;
}
