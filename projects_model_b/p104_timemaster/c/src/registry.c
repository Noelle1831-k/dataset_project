#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

static bool reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    size_t next = registry->capacity == 0 ? 16 : registry->capacity * 2;
    while (next < needed) {
        next *= 2;
    }
    Task **grown = (Task **)realloc(registry->items, next * sizeof(Task *));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->capacity = next;
    return true;
}

Task *reg_find(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index]->id, id) == 0) {
            return registry->items[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *registry, const char *id) {
    return reg_find(registry, id) != NULL;
}

bool reg_insert(Registry *registry, const Task *task) {
    Task *copy = (Task *)malloc(sizeof(Task));
    if (copy == NULL) {
        return false;
    }
    *copy = *task;
    if (!reg_reserve(registry, registry->count + 1)) {
        free(copy);
        return false;
    }
    registry->items[registry->count++] = copy;
    return true;
}

bool reg_replace(Registry *registry, const Task *task) {
    Task *existing = reg_find(registry, task->id);
    if (existing != NULL) {
        *existing = *task;
        return true;
    }
    return reg_insert(registry, task);
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index]->id, id) == 0) {
            free(registry->items[index]);
            for (size_t move = index + 1; move < registry->count; move++) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

int64_t reg_day_load(const Registry *registry, int64_t day) {
    int64_t load = 0;
    for (size_t index = 0; index < registry->count; index++) {
        const Task *task = registry->items[index];
        if (task->day == day && task->state != ST_SKIPPED) {
            load += task->dur;
        }
    }
    return load;
}

void reg_free(Registry *registry) {
    for (size_t index = 0; index < registry->count; index++) {
        free(registry->items[index]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}
