#include "common.h"

static bool reg_ensure(Registry *registry, size_t need) {
    Task *items;
    size_t capacity;
    if (need <= registry->cap) {
        return true;
    }
    capacity = registry->cap == 0 ? 8 : registry->cap * 2;
    while (capacity < need) {
        capacity *= 2;
    }
    items = (Task *)realloc(registry->items, capacity * sizeof(Task));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->cap = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_clear(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

bool reg_add(Registry *registry, const Task *task) {
    if (reg_get(registry, task->id) != NULL) {
        return false;
    }
    if (!reg_ensure(registry, registry->len + 1)) {
        return false;
    }
    registry->items[registry->len] = *task;
    registry->len++;
    return true;
}

bool reg_replace(Registry *registry, const Task *task) {
    Task *found = reg_get(registry, task->id);
    if (found == NULL) {
        return false;
    }
    *found = *task;
    return true;
}

Task *reg_get(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t remaining = registry->len - index - 1;
            if (remaining > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        remaining * sizeof(Task));
            }
            registry->len--;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->len;
}

Task *reg_at(Registry *registry, size_t index) {
    if (index >= registry->len) {
        return NULL;
    }
    return &registry->items[index];
}

bool reg_valid_ident(const char *id) {
    return dom_valid_atom(id, 16);
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->items = NULL;
    snapshot->len = 0;
    if (registry->len == 0) {
        return;
    }
    snapshot->items = (Task *)malloc(registry->len * sizeof(Task));
    if (snapshot->items == NULL) {
        return;
    }
    memcpy(snapshot->items, registry->items, registry->len * sizeof(Task));
    snapshot->len = registry->len;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    reg_clear(registry);
    if (snapshot->len == 0) {
        return;
    }
    registry->items = (Task *)malloc(snapshot->len * sizeof(Task));
    if (registry->items == NULL) {
        return;
    }
    memcpy(registry->items, snapshot->items, snapshot->len * sizeof(Task));
    registry->len = snapshot->len;
    registry->cap = snapshot->len;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->len = 0;
}
