#include "common.h"

StatusCode reg_init(Registry *registry) {
    registry->items = NULL;
    registry->size = 0;
    registry->capacity = 0;
    registry->turn = 0;
    return ST_OK;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->size = 0;
    registry->capacity = 0;
}

size_t reg_size(const Registry *registry) {
    return registry->size;
}

bool reg_has(const Registry *registry, const char *kid) {
    for (size_t index = 0; index < registry->size; index += 1) {
        if (strcmp(registry->items[index].kid, kid) == 0) {
            return true;
        }
    }
    return false;
}

Kingdom *reg_get(Registry *registry, const char *kid) {
    for (size_t index = 0; index < registry->size; index += 1) {
        if (strcmp(registry->items[index].kid, kid) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Kingdom *kingdom) {
    if (reg_has(registry, kingdom->kid)) {
        return ST_DUP;
    }
    if (registry->size == registry->capacity) {
        size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Kingdom *grown = (Kingdom *)realloc(registry->items, next * sizeof(Kingdom));
        if (grown == NULL) {
            return ST_LIMIT;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->size] = *kingdom;
    registry->size += 1;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *kid) {
    for (size_t index = 0; index < registry->size; index += 1) {
        if (strcmp(registry->items[index].kid, kid) == 0) {
            size_t tail = registry->size - index - 1;
            if (tail > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        tail * sizeof(Kingdom));
            }
            registry->size -= 1;
            return true;
        }
    }
    return false;
}

StatusCode reg_restore(Registry *registry, const char *kid, const Kingdom *kingdom) {
    Kingdom *existing = reg_get(registry, kid);
    if (existing != NULL) {
        *existing = *kingdom;
        return ST_OK;
    }
    return reg_add(registry, kingdom);
}

void reg_totals(const Registry *registry, int64_t *gold, int64_t *grain, int64_t *troops) {
    int64_t sum_gold = 0;
    int64_t sum_grain = 0;
    int64_t sum_troops = 0;
    for (size_t index = 0; index < registry->size; index += 1) {
        sum_gold += registry->items[index].gold;
        sum_grain += registry->items[index].grain;
        sum_troops += registry->items[index].troops;
    }
    *gold = sum_gold;
    *grain = sum_grain;
    *troops = sum_troops;
}
