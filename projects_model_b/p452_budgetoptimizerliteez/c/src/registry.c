#include "common.h"

bool reg_init(Registry *registry) {
    registry->count = 0;
    registry->capacity = 16;
    registry->items = (Budget *)malloc(registry->capacity * sizeof(Budget));
    return registry->items != NULL;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_add(Registry *registry, const Budget *budget) {
    if (reg_get(registry, budget->id) != NULL) {
        return false;
    }
    if (registry->count == registry->capacity) {
        size_t next = registry->capacity * 2;
        Budget *grown = (Budget *)realloc(registry->items, next * sizeof(Budget));
        if (grown == NULL) {
            return false;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count] = *budget;
    registry->count++;
    return true;
}

Budget *reg_get(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

void reg_erase(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t tail = (registry->count - index - 1) * sizeof(Budget);
            if (tail > 0) {
                memmove(&registry->items[index], &registry->items[index + 1], tail);
            }
            registry->count--;
            return;
        }
    }
}

bool reg_mark_removed(Registry *registry, const char *id) {
    Budget *budget = reg_get(registry, id);
    if (budget == NULL || !budget->active) {
        return false;
    }
    budget->active = false;
    return true;
}

bool reg_restore(Registry *registry, const Budget *snapshot) {
    Budget *existing = reg_get(registry, snapshot->id);
    Budget restored = *snapshot;
    restored.active = true;
    if (existing != NULL) {
        *existing = restored;
        return true;
    }
    return reg_add(registry, &restored);
}

Budget **reg_active(Registry *registry, size_t *count) {
    size_t found = 0;
    Budget **result;
    for (size_t index = 0; index < registry->count; index++) {
        if (registry->items[index].active) {
            found++;
        }
    }
    *count = 0;
    if (found == 0) {
        return NULL;
    }
    result = (Budget **)malloc(found * sizeof(Budget *));
    if (result == NULL) {
        return NULL;
    }
    size_t slot = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (registry->items[index].active) {
            result[slot] = &registry->items[index];
            slot++;
        }
    }
    *count = found;
    return result;
}

i64 reg_removed_count(const Registry *registry) {
    i64 count = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (!registry->items[index].active) {
            count++;
        }
    }
    return count;
}
