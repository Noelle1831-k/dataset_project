#include "common.h"

static int compare_ident(const void *left, const void *right) {
    const Pattern *a = *(const Pattern *const *)left;
    const Pattern *b = *(const Pattern *const *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

StatusCode reg_add(Registry *registry, const Pattern *pattern) {
    if (reg_has(registry, pattern->ident)) return ST_EXISTS;
    if (registry->count >= PATT_MAX) return ST_INTERNAL;
    registry->items[registry->count] = *pattern;
    registry->count += 1;
    return ST_OK;
}

Pattern *reg_get(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) return &registry->items[index];
    }
    return NULL;
}

bool reg_has(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) return true;
    }
    return false;
}

int reg_all(const Registry *registry, PatternList *list) {
    list->count = registry->count;
    for (int index = 0; index < registry->count; ++index) {
        list->items[index] = &registry->items[index];
    }
    qsort(list->items, (size_t)list->count, sizeof(const Pattern *), compare_ident);
    return list->count;
}

int reg_sound(const Registry *registry, const char *sound, PatternList *list) {
    list->count = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].sound, sound) == 0) {
            list->items[list->count++] = &registry->items[index];
        }
    }
    qsort(list->items, (size_t)list->count, sizeof(const Pattern *), compare_ident);
    return list->count;
}

void reg_record_change(Registry *registry) { registry->mutations += 1; }
void reg_record_placement(Registry *registry) { registry->placements += 1; }

Aggregate reg_aggregate(const Registry *registry) {
    Aggregate total;
    memset(&total, 0, sizeof(total));
    total.patterns = registry->count;
    for (int index = 0; index < registry->count; ++index) {
        total.hits += dom_hits(&registry->items[index]);
        total.velocity_sum += dom_velocity_sum(&registry->items[index]);
    }
    total.mutations = registry->mutations;
    total.placements = registry->placements;
    return total;
}
