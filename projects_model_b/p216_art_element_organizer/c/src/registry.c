#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->total_weight = 0;
}

Element *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

int reg_add(Registry *registry, const Element *element) {
    if (registry->count >= MAX_ELEMENTS) return 0;
    if (reg_find(registry, element->id) != NULL) return 0;
    registry->items[registry->count] = *element;
    registry->count++;
    registry->total_weight += element->weight;
    return 1;
}

int reg_replace(Registry *registry, const Element *element) {
    Element *target = reg_find(registry, element->id);
    if (target == NULL) return 0;
    registry->total_weight += element->weight - target->weight;
    *target = *element;
    return 1;
}

int reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) != 0) continue;
        registry->total_weight -= registry->items[index].weight;
        for (size_t slot = index + 1; slot < registry->count; slot++) {
            registry->items[slot - 1] = registry->items[slot];
        }
        registry->count--;
        return 1;
    }
    return 0;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    for (size_t index = 0; index < registry->count; index++) {
        snapshot->items[index] = registry->items[index];
    }
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    registry->total_weight = 0;
    for (size_t index = 0; index < snapshot->count; index++) {
        registry->items[index] = snapshot->items[index];
        registry->total_weight += snapshot->items[index].weight;
    }
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total(const Registry *registry) {
    return registry->total_weight;
}
