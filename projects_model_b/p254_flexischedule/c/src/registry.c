#include "common.h"

static int compare_id(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    return (a->id > b->id) - (a->id < b->id);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, int id) {
    for (int i = 0; i < registry->count; ++i) {
        if (registry->items[i].id == id) return i;
    }
    return -1;
}

Task *reg_get(Registry *registry, int id) {
    int index = reg_find(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}

bool reg_has(const Registry *registry, int id) {
    return reg_find(registry, id) >= 0;
}

bool reg_add(Registry *registry, const Task *task) {
    if (registry->count >= REG_MAX_TASKS) return false;
    registry->items[registry->count++] = *task;
    return true;
}

bool reg_replace(Registry *registry, const Task *task) {
    int index = reg_find(registry, task->id);
    if (index < 0) return false;
    registry->items[index] = *task;
    return true;
}

bool reg_remove(Registry *registry, int id) {
    int index = reg_find(registry, id);
    if (index < 0) return false;
    for (int i = index; i + 1 < registry->count; ++i) {
        registry->items[i] = registry->items[i + 1];
    }
    --registry->count;
    return true;
}

void reg_sorted(const Registry *registry, Task *out, int *count) {
    memcpy(out, registry->items, (size_t)registry->count * sizeof(Task));
    qsort(out, (size_t)registry->count, sizeof(Task), compare_id);
    *count = registry->count;
}

void reg_active(const Registry *registry, Task *out, int *count) {
    Task sorted[REG_MAX_TASKS];
    int total = 0, active = 0;
    reg_sorted(registry, sorted, &total);
    for (int i = 0; i < total; ++i) {
        if (strcmp(sorted[i].status, "ACTIVE") == 0) out[active++] = sorted[i];
    }
    *count = active;
}

Snapshot reg_snapshot(const Registry *registry) {
    Snapshot snapshot;
    snapshot.count = registry->count;
    snapshot.items = NULL;
    if (snapshot.count > 0) {
        snapshot.items = (Task *)malloc((size_t)snapshot.count * sizeof(Task));
        if (snapshot.items != NULL) {
            memcpy(snapshot.items, registry->items, (size_t)snapshot.count * sizeof(Task));
        } else {
            snapshot.count = 0;
        }
    }
    return snapshot;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(registry->items, snapshot->items, (size_t)snapshot->count * sizeof(Task));
    }
}
