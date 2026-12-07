#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_clear(Registry *registry) {
    for (size_t index = 0; index < registry->len; ++index) dom_clear(&registry->items[index]);
    free(registry->items);
    reg_init(registry);
}

static StatusCode reg_reserve(Registry *registry, size_t need) {
    if (need <= registry->cap) return ST_OK;
    size_t next = registry->cap == 0 ? 4 : registry->cap;
    while (next < need) next *= 2;
    Series *grown = realloc(registry->items, next * sizeof(Series));
    if (grown == NULL) return ST_BAD_ARG;
    registry->items = grown;
    registry->cap = next;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const Series *series) {
    if (reg_get(registry, series->id) != NULL) return ST_DUPLICATE;
    StatusCode status = reg_reserve(registry, registry->len + 1);
    if (status != ST_OK) return status;
    status = dom_clone(&registry->items[registry->len], series);
    if (status != ST_OK) return status;
    ++registry->len;
    return ST_OK;
}

Series *reg_get(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) != 0) continue;
        dom_clear(&registry->items[index]);
        if (index + 1 < registry->len) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (registry->len - index - 1) * sizeof(Series));
        }
        --registry->len;
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

size_t reg_size(const Registry *registry) {
    return registry->len;
}

i64 reg_metric_count(const Registry *registry, const char *metric) {
    i64 count = 0;
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].metric, metric) == 0) ++count;
    }
    return count;
}

StatusCode reg_clone(const Registry *source, Registry *target) {
    reg_init(target);
    StatusCode status = reg_reserve(target, source->len);
    if (status != ST_OK) return status;
    for (size_t index = 0; index < source->len; ++index) {
        status = dom_clone(&target->items[index], &source->items[index]);
        if (status != ST_OK) {
            reg_clear(target);
            return status;
        }
        ++target->len;
    }
    return ST_OK;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    reg_clear(registry);
    reg_clone(snapshot, registry);
}
