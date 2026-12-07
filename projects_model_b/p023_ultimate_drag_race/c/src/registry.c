#include "common.h"

static int reg_compare_id(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

void reg_clear(Registry *registry) {
    registry->count = 0;
}

Racer *reg_find(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Racer *racer) {
    if (registry->count >= DRC_MAX_RACERS) {
        return ST_CAPACITY;
    }
    if (reg_find(registry, racer->id) != NULL) {
        return ST_DUPLICATE_ID;
    }
    registry->items[registry->count] = *racer;
    registry->count += 1;
    return ST_OK;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_sorted(const Registry *registry, RacerList *out) {
    int index;
    out->count = registry->count;
    for (index = 0; index < registry->count; index += 1) {
        out->items[index] = registry->items[index];
    }
    qsort(out->items, (size_t)out->count, sizeof(Racer), reg_compare_id);
}

void reg_restore(Registry *registry, const RacerList *snapshot) {
    int index;
    registry->count = snapshot->count;
    for (index = 0; index < snapshot->count; index += 1) {
        registry->items[index] = snapshot->items[index];
    }
}
