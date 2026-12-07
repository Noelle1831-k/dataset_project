#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->version = 0;
}

Task *reg_find(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            return &registry->tasks[index];
        }
    }
    return NULL;
}

StatusCode reg_insert(Registry *registry, const Task *task) {
    if (registry->count >= SCHED_MAX_TASKS) {
        return ST_DOMAIN;
    }
    registry->tasks[registry->count] = *task;
    registry->count++;
    return ST_OK;
}

void reg_replace(Registry *registry, const Task *task) {
    Task *found = reg_find(registry, task->id);
    if (found != NULL) {
        *found = *task;
    }
}

bool reg_remove(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            registry->tasks[index] = registry->tasks[registry->count - 1];
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
    out->version = registry->version;
    out->count = registry->count;
    memcpy(out->tasks, registry->tasks, sizeof(Task) * (size_t)registry->count);
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->version = snapshot->version;
    registry->count = snapshot->count;
    memcpy(registry->tasks, snapshot->tasks, sizeof(Task) * (size_t)snapshot->count);
}

int64_t reg_advance(Registry *registry) {
    registry->version++;
    return registry->version;
}
