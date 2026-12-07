#include "common.h"

static int task_id_compare(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    return strcmp(first->id, second->id);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(Registry));
}

Task *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            return &registry->tasks[index];
        }
    }
    return NULL;
}

void reg_add(Registry *registry, const Task *task) {
    if (registry->count >= MAX_TASKS) {
        return;
    }
    registry->tasks[registry->count] = *task;
    registry->count++;
    registry->revision++;
}

void reg_replace(Registry *registry, const Task *task) {
    Task *existing = reg_find(registry, task->id);
    if (existing == NULL) {
        reg_add(registry, task);
        return;
    }
    *existing = *task;
    registry->revision++;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            for (int move = index + 1; move < registry->count; move++) {
                registry->tasks[move - 1] = registry->tasks[move];
            }
            registry->count--;
            registry->revision++;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_export_sorted(const Registry *registry, Task *dest, int capacity) {
    int total = registry->count < capacity ? registry->count : capacity;
    if (total > 0) {
        memcpy(dest, registry->tasks, (size_t)total * sizeof(Task));
        qsort(dest, (size_t)total, sizeof(Task), task_id_compare);
    }
    return total;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    int total = snapshot->count;
    if (total > MAX_TASKS) {
        total = MAX_TASKS;
    }
    if (total > 0) {
        memcpy(registry->tasks, snapshot->tasks, (size_t)total * sizeof(Task));
    }
    registry->count = total;
    registry->revision = snapshot->revision;
}

Task *reg_conflict(const Registry *registry, const Task *candidate,
                   const char *exclude_id) {
    int best = -1;
    for (int index = 0; index < registry->count; index++) {
        const Task *task = &registry->tasks[index];
        if (strcmp(task->id, candidate->id) == 0 ||
            (exclude_id != NULL && strcmp(task->id, exclude_id) == 0)) {
            continue;
        }
        if (!dom_overlaps(candidate, task)) {
            continue;
        }
        if (best < 0 || task->start < registry->tasks[best].start ||
            (task->start == registry->tasks[best].start &&
             strcmp(task->id, registry->tasks[best].id) < 0)) {
            best = index;
        }
    }
    if (best < 0) {
        return NULL;
    }
    return (Task *)&registry->tasks[best];
}

int64_t reg_planned_count(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        if (registry->tasks[index].status == TS_PLANNED) {
            total++;
        }
    }
    return total;
}
