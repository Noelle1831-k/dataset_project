#include "common.h"

static StatusCode reg_grow(Registry *registry) {
    size_t capacity = registry->capacity == 0 ? REG_INITIAL : registry->capacity * 2;
    Task *items = NULL;
    if (capacity > SIZE_MAX / sizeof(Task)) {
        return ST_INTERNAL;
    }
    items = (Task *)realloc(registry->items, capacity * sizeof(Task));
    if (items == NULL) {
        return ST_INTERNAL;
    }
    registry->items = items;
    registry->capacity = capacity;
    return ST_OK;
}

StatusCode reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    return reg_grow(registry);
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

StatusCode reg_add(Registry *registry, const Task *task) {
    if (reg_find(registry, task->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (registry->count == registry->capacity) {
        StatusCode status = reg_grow(registry);
        if (status != ST_OK) {
            return status;
        }
    }
    registry->items[registry->count] = *task;
    registry->count++;
    return ST_OK;
}

Task *reg_find(Registry *registry, const char *task_id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, task_id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_put(Registry *registry, const Task *task) {
    Task *existing = reg_find(registry, task->id);
    if (existing == NULL) {
        return ST_NOT_FOUND;
    }
    *existing = *task;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *task_id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, task_id) == 0) {
            for (size_t cursor = index + 1; cursor < registry->count; cursor++) {
                registry->items[cursor - 1] = registry->items[cursor];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

bool reg_has_conflict(const Registry *registry, const Task *task) {
    if (task->start < 0 || task->start + task->duration > DAY_MINUTES) {
        return true;
    }
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, task->id) != 0 &&
            dom_conflict(task, &registry->items[index])) {
            return true;
        }
    }
    return false;
}

size_t reg_scheduled_count(const Registry *registry) {
    size_t count = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (dom_scheduled(&registry->items[index])) {
            count++;
        }
    }
    return count;
}

int64_t reg_scheduled_minutes(const Registry *registry) {
    int64_t minutes = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (dom_scheduled(&registry->items[index])) {
            minutes += registry->items[index].duration;
        }
    }
    return minutes;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->items = NULL;
    snapshot->count = registry->count;
    if (registry->count == 0) {
        return ST_OK;
    }
    snapshot->items = (Task *)malloc(registry->count * sizeof(Task));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return ST_INTERNAL;
    }
    memcpy(snapshot->items, registry->items, registry->count * sizeof(Task));
    return ST_OK;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    Task *items = NULL;
    if (snapshot->count > 0) {
        items = (Task *)malloc(snapshot->count * sizeof(Task));
        if (items == NULL) {
            return;
        }
        memcpy(items, snapshot->items, snapshot->count * sizeof(Task));
    }
    free(registry->items);
    registry->items = items;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
}
