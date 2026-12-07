#include "common.h"

static bool reg_ensure(Registry *registry, size_t need) {
    if (registry->cap >= need) {
        return true;
    }
    size_t capacity = registry->cap == 0 ? 16 : registry->cap * 2;
    while (capacity < need) {
        capacity *= 2;
    }
    Athlete *grown = realloc(registry->items, capacity * sizeof(Athlete));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->cap = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

int reg_find(const Registry *registry, int64_t id) {
    for (size_t i = 0; i < registry->len; i += 1) {
        if (registry->items[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

Athlete *reg_get(Registry *registry, int64_t id) {
    int index = reg_find(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}

int reg_add(Registry *registry, const Athlete *athlete) {
    if (reg_find(registry, athlete->id) >= 0) {
        return ST_EXISTS;
    }
    if (!reg_ensure(registry, registry->len + 1)) {
        return ST_BAD_ARG;
    }
    registry->items[registry->len] = *athlete;
    registry->len += 1;
    return ST_OK;
}

int reg_remove(Registry *registry, int64_t id) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    for (size_t i = (size_t)index + 1; i < registry->len; i += 1) {
        registry->items[i - 1] = registry->items[i];
    }
    registry->len -= 1;
    return ST_OK;
}

Athlete *reg_all(const Registry *registry, size_t *count) {
    *count = registry->len;
    if (registry->len == 0) {
        return NULL;
    }
    Athlete *copy = malloc(registry->len * sizeof(Athlete));
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(copy, registry->items, registry->len * sizeof(Athlete));
    return copy;
}

int reg_count(const Registry *registry) {
    return (int)registry->len;
}

int64_t reg_total_matches(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->len; i += 1) {
        total += registry->items[i].matches;
    }
    return total;
}

int reg_sports_count(const Registry *registry) {
    int distinct = 0;
    for (size_t i = 0; i < registry->len; i += 1) {
        bool seen = false;
        for (size_t j = 0; j < i; j += 1) {
            if (strcmp(registry->items[i].sport, registry->items[j].sport) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct += 1;
        }
    }
    return distinct;
}

Snapshot reg_snapshot(const Registry *registry) {
    Snapshot snapshot;
    snapshot.len = registry->len;
    snapshot.items = NULL;
    if (registry->len > 0) {
        snapshot.items = malloc(registry->len * sizeof(Athlete));
        if (snapshot.items != NULL) {
            memcpy(snapshot.items, registry->items, registry->len * sizeof(Athlete));
        } else {
            snapshot.len = 0;
        }
    }
    return snapshot;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    if (!reg_ensure(registry, snapshot->len)) {
        return;
    }
    if (snapshot->len > 0) {
        memcpy(registry->items, snapshot->items, snapshot->len * sizeof(Athlete));
    }
    registry->len = snapshot->len;
}
