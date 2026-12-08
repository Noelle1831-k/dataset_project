#include "common.h"

static int by_uid(const void *left, const void *right) {
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    return strcmp(a->uid, b->uid);
}

void reg_clear(Registry *registry) { registry->count = 0; }

StatusCode reg_add(Registry *registry, const Unit *unit) {
    if (reg_get(registry, unit->uid) != NULL) return ST_DUPLICATE;
    if (registry->count >= MAX_UNITS) return ST_BOUNDS;
    registry->items[registry->count++] = *unit;
    return ST_OK;
}

Unit *reg_get(Registry *registry, const char *uid) {
    for (int i = 0; i < registry->count; ++i) if (strcmp(registry->items[i].uid, uid) == 0) return &registry->items[i];
    return NULL;
}

bool reg_remove(Registry *registry, const char *uid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].uid, uid) == 0) {
            registry->items[i] = registry->items[registry->count - 1];
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_all(Registry *registry, Unit *out, int *count) {
    memcpy(out, registry->items, (size_t)registry->count * sizeof(Unit));
    *count = registry->count;
    qsort(out, (size_t)*count, sizeof(Unit), by_uid);
}

void reg_snapshot(Registry *registry, Snapshot *out) {
    out->count = registry->count;
    for (int i = 0; i < registry->count; ++i) out->units[i] = registry->items[i];
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    for (int i = 0; i < snapshot->count; ++i) registry->items[i] = snapshot->units[i];
}

int reg_count(const Registry *registry) { return registry->count; }
int reg_count_side(const Registry *registry, char side) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) if (registry->items[i].side == side) total += 1;
    return total;
}
int reg_active(const Registry *registry, char side) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) if (registry->items[i].side == side && registry->items[i].hp > 0) total += 1;
    return total;
}
