#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Layer *reg_get(Registry *registry, const char *id) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->layers[index].id, id) == 0) return &registry->layers[index];
    }
    return NULL;
}

int reg_has(const Registry *registry, const char *id) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->layers[index].id, id) == 0) return 1;
    }
    return 0;
}

int reg_add(Registry *registry, const Layer *layer) {
    if (registry->count >= DOM_MAX_LAYERS) return 0;
    registry->layers[registry->count] = *layer;
    registry->count += 1;
    return 1;
}

void reg_remove(Registry *registry, const char *id) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->layers[index].id, id) == 0) {
            int remaining = registry->count - index - 1;
            if (remaining > 0) {
                memmove(&registry->layers[index], &registry->layers[index + 1],
                        (size_t)remaining * sizeof(Layer));
            }
            registry->count -= 1;
            return;
        }
    }
}

void reg_restore(Registry *registry, const Layer *layer) {
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->layers[index].id, layer->id) == 0) {
            registry->layers[index] = *layer;
            return;
        }
    }
    reg_add(registry, layer);
}

int64_t reg_count(const Registry *registry) {
    return (int64_t)registry->count;
}

int64_t reg_next_z(const Registry *registry) {
    int64_t largest = -1;
    int index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (registry->layers[index].z > largest) largest = registry->layers[index].z;
    }
    return largest + 1;
}

Totals reg_totals(const Registry *registry) {
    Totals totals;
    int index = 0;
    memset(&totals, 0, sizeof(totals));
    for (index = 0; index < registry->count; index += 1) {
        totals.strokes += registry->layers[index].strokes;
        totals.erases += registry->layers[index].erases;
        totals.coverage += registry->layers[index].coverage;
    }
    return totals;
}
