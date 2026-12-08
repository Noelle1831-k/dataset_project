#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    Task *grown;
    size_t capacity;
    if (needed <= registry->capacity) {
        return true;
    }
    capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Task *)realloc(registry->tasks, capacity * sizeof(Task));
    if (grown == NULL) {
        return false;
    }
    registry->tasks = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->window_begin = 0;
    registry->window_end = HORIZON_END;
}

void reg_free(Registry *registry) {
    free(registry->tasks);
    memset(registry, 0, sizeof(*registry));
}

bool reg_add(Registry *registry, const Task *task) {
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->tasks[registry->count++] = *task;
    return true;
}

Task *reg_get(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            return &registry->tasks[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->tasks[index].id, id) == 0) {
            memmove(&registry->tasks[index], &registry->tasks[index + 1],
                    (registry->count - index - 1) * sizeof(Task));
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_replace(Registry *registry, const Task *task) {
    Task *found = reg_get(registry, task->id);
    if (found != NULL) {
        *found = *task;
    }
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

const Task *reg_at(const Registry *registry, size_t index) {
    return index < registry->count ? &registry->tasks[index] : NULL;
}

size_t reg_scheduled_count(const Registry *registry) {
    size_t index;
    size_t scheduled = 0;
    for (index = 0; index < registry->count; index++) {
        if (dom_scheduled(&registry->tasks[index])) {
            scheduled++;
        }
    }
    return scheduled;
}

void reg_set_window(Registry *registry, int64_t begin, int64_t end) {
    registry->window_begin = begin;
    registry->window_end = end;
}

bool reg_snapshot(const Registry *registry, Snapshot *out) {
    out->window_begin = registry->window_begin;
    out->window_end = registry->window_end;
    out->count = registry->count;
    out->tasks = NULL;
    if (registry->count > 0) {
        out->tasks = (Task *)malloc(registry->count * sizeof(Task));
        if (out->tasks == NULL) {
            out->count = 0;
            return false;
        }
        memcpy(out->tasks, registry->tasks, registry->count * sizeof(Task));
    }
    return true;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->tasks);
    snapshot->tasks = NULL;
    snapshot->count = 0;
}

bool reg_restore(Registry *registry, Snapshot *snapshot) {
    free(registry->tasks);
    registry->tasks = snapshot->tasks;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    registry->window_begin = snapshot->window_begin;
    registry->window_end = snapshot->window_end;
    snapshot->tasks = NULL;
    snapshot->count = 0;
    return true;
}
