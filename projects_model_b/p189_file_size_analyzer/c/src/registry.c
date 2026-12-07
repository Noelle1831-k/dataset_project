#include "common.h"

static StatusCode ensure_capacity(Registry *registry, size_t needed) {
    if (needed <= registry->cap) return ST_OK;
    size_t next = registry->cap == 0 ? 16 : registry->cap * 2;
    while (next < needed) next *= 2;
    Record *grown = (Record *)realloc(registry->items, next * sizeof(Record));
    if (grown == NULL) return ST_INTERNAL;
    registry->items = grown;
    registry->cap = next;
    return ST_OK;
}

static size_t locate(const Registry *registry, int64_t id) {
    for (size_t i = 0; i < registry->len; ++i) {
        if (registry->items[i].id == id) return i;
    }
    return registry->len;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

StatusCode reg_add(Registry *registry, const Record *record) {
    if (locate(registry, record->id) < registry->len) return ST_EXISTS;
    StatusCode status = ensure_capacity(registry, registry->len + 1);
    if (status != ST_OK) return status;
    registry->items[registry->len++] = *record;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const Record *record) {
    size_t index = locate(registry, record->id);
    if (index < registry->len) {
        registry->items[index] = *record;
        return ST_OK;
    }
    return reg_add(registry, record);
}

Record *reg_get(Registry *registry, int64_t id) {
    size_t index = locate(registry, id);
    if (index >= registry->len) return NULL;
    return &registry->items[index];
}

StatusCode reg_discard(Registry *registry, int64_t id) {
    size_t index = locate(registry, id);
    if (index >= registry->len) return ST_NOT_FOUND;
    registry->items[index] = registry->items[registry->len - 1];
    registry->len -= 1;
    return ST_OK;
}

size_t reg_count(const Registry *registry) {
    return registry->len;
}

int64_t reg_total_size(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->len; ++i) total += registry->items[i].size;
    return total;
}

Record *reg_records(const Registry *registry, size_t *count) {
    *count = registry->len;
    if (registry->len == 0) return NULL;
    Record *rows = (Record *)malloc(registry->len * sizeof(Record));
    if (rows == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(rows, registry->items, registry->len * sizeof(Record));
    qsort(rows, registry->len, sizeof(Record), dom_compare_records);
    return rows;
}
