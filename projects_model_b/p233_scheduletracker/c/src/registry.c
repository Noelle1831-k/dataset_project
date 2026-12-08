#include "common.h"

static bool reg_grow(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (next < needed) {
        next *= 2;
    }
    Task *items = realloc(registry->items, next * sizeof(Task));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = next;
    return true;
}

static int compare_ids(const void *left, const void *right) {
    const Task *a = left;
    const Task *b = right;
    if (a->task_id < b->task_id) return -1;
    if (a->task_id > b->task_id) return 1;
    return 0;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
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

const Task *reg_get(const Registry *registry, int64_t task_id) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (registry->items[index].task_id == task_id) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, int64_t task_id) {
    return reg_get(registry, task_id) != NULL;
}

StatusCode reg_add(Registry *registry, const Task *task) {
    if (reg_contains(registry, task->task_id)) {
        return ST_DUPLICATE;
    }
    if (!reg_grow(registry, registry->count + 1)) {
        return ST_NO_MEMORY;
    }
    registry->items[registry->count] = *task;
    registry->count += 1;
    return ST_OK;
}

bool reg_replace(Registry *registry, const Task *task) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (registry->items[index].task_id == task->task_id) {
            registry->items[index] = *task;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, int64_t task_id) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (registry->items[index].task_id == task_id) {
            for (size_t move = index; move + 1 < registry->count; ++move) {
                registry->items[move] = registry->items[move + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

Task *reg_all_sorted(const Registry *registry, int64_t *out_count) {
    *out_count = (int64_t)registry->count;
    if (registry->count == 0) {
        return NULL;
    }
    Task *result = malloc(registry->count * sizeof(Task));
    if (result == NULL) {
        *out_count = 0;
        return NULL;
    }
    memcpy(result, registry->items, registry->count * sizeof(Task));
    qsort(result, registry->count, sizeof(Task), compare_ids);
    return result;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->tasks = NULL;
    snapshot->count = registry->count;
    if (registry->count == 0) {
        return ST_OK;
    }
    snapshot->tasks = malloc(registry->count * sizeof(Task));
    if (snapshot->tasks == NULL) {
        snapshot->count = 0;
        return ST_NO_MEMORY;
    }
    memcpy(snapshot->tasks, registry->items, registry->count * sizeof(Task));
    return ST_OK;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->tasks);
    snapshot->tasks = NULL;
    snapshot->count = 0;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    reg_free(registry);
    if (snapshot->count == 0) {
        return;
    }
    registry->items = malloc(snapshot->count * sizeof(Task));
    if (registry->items == NULL) {
        return;
    }
    memcpy(registry->items, snapshot->tasks, snapshot->count * sizeof(Task));
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
}
