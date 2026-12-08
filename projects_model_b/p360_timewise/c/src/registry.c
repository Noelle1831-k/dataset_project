#include "common.h"

void reg_init(TaskRegistry *registry) {
    registry->count = 0;
}

bool reg_add(TaskRegistry *registry, const Task *task) {
    if (reg_get(registry, task->id) != NULL || registry->count >= TW_MAX_TASKS) return false;
    registry->tasks[registry->count] = *task;
    ++registry->count;
    return true;
}

Task *reg_get(TaskRegistry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->tasks[index].id, id) == 0) return &registry->tasks[index];
    }
    return NULL;
}

bool reg_remove(TaskRegistry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->tasks[index].id, id) != 0) continue;
        for (int move = index + 1; move < registry->count; ++move) {
            registry->tasks[move - 1] = registry->tasks[move];
        }
        --registry->count;
        return true;
    }
    return false;
}

void reg_snapshot(const TaskRegistry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    for (int index = 0; index < registry->count; ++index) {
        snapshot->tasks[index] = registry->tasks[index];
    }
}

void reg_restore(TaskRegistry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    for (int index = 0; index < snapshot->count; ++index) {
        registry->tasks[index] = snapshot->tasks[index];
    }
}

int reg_count_status(const TaskRegistry *registry, const char *status) {
    int total = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(dom_status(&registry->tasks[index]), status) == 0) ++total;
    }
    return total;
}

void reg_totals(const TaskRegistry *registry, int64_t *estimate, int64_t *spent) {
    *estimate = 0;
    *spent = 0;
    for (int index = 0; index < registry->count; ++index) {
        *estimate += registry->tasks[index].estimate;
        *spent += registry->tasks[index].spent;
    }
}
