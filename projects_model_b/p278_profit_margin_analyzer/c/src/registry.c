#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Entity *reg_find(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Entity *entity) {
    if (registry->count >= MAX_ENTITIES || reg_find(registry, entity->id) != NULL) {
        return false;
    }
    registry->items[registry->count] = *entity;
    registry->count += 1;
    return true;
}

bool reg_replace(Registry *registry, const Entity *entity) {
    Entity *existing = reg_find(registry, entity->id);
    if (existing == NULL) {
        return false;
    }
    *existing = *entity;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (size_t j = i + 1; j < registry->count; ++j) {
                registry->items[j - 1] = registry->items[j];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_totals(const Registry *registry, int64_t *revenue, int64_t *cost) {
    *revenue = 0;
    *cost = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        *revenue += registry->items[i].revenue;
        *cost += registry->items[i].cost;
    }
}

size_t reg_loss_count(const Registry *registry) {
    size_t losses = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        if (dom_profit(&registry->items[i]) < 0) {
            losses += 1;
        }
    }
    return losses;
}
