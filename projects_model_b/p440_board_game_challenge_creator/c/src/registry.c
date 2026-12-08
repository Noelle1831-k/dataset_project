#include "common.h"

bool reg_init(Registry *registry) {
    registry->items = malloc(sizeof(Challenge) * REG_INIT_CAP);
    registry->count = 0;
    registry->cap = REG_INIT_CAP;
    registry->rev = 0;
    return registry->items != NULL;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

StatusCode reg_add(Registry *registry, const Challenge *challenge) {
    if (reg_has(registry, challenge->cid)) {
        return ST_DUPLICATE;
    }
    if (registry->count == registry->cap) {
        int next = registry->cap * 2;
        Challenge *grown = realloc(registry->items, sizeof(Challenge) * (size_t)next);
        if (grown == NULL) {
            return ST_LIMIT;
        }
        registry->items = grown;
        registry->cap = next;
    }
    registry->items[registry->count] = *challenge;
    registry->count += 1;
    registry->rev += 1;
    return ST_OK;
}

Challenge *reg_find(Registry *registry, const char *cid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].cid, cid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_has(Registry *registry, const char *cid) {
    return reg_find(registry, cid) != NULL;
}

Snapshot reg_snapshot(Registry *registry) {
    Snapshot snapshot;
    snapshot.count = registry->count;
    snapshot.rev = registry->rev;
    snapshot.items = NULL;
    if (registry->count > 0) {
        size_t bytes = sizeof(Challenge) * (size_t)registry->count;
        snapshot.items = malloc(bytes);
        if (snapshot.items != NULL) {
            memcpy(snapshot.items, registry->items, bytes);
        }
    }
    return snapshot;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    if (snapshot->count > registry->cap) {
        Challenge *grown = realloc(registry->items,
                                   sizeof(Challenge) * (size_t)snapshot->count);
        if (grown == NULL) {
            return;
        }
        registry->items = grown;
        registry->cap = snapshot->count;
    }
    if (snapshot->count > 0 && snapshot->items != NULL) {
        memcpy(registry->items, snapshot->items,
               sizeof(Challenge) * (size_t)snapshot->count);
    }
    registry->count = snapshot->count;
    registry->rev = snapshot->rev;
}

int64_t reg_bump(Registry *registry) {
    registry->rev += 1;
    return registry->rev;
}
