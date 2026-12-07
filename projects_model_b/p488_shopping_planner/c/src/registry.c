#include "common.h"

void reg_init(Registry *registry) {
    registry->rows = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->rows);
    reg_init(registry);
}

int reg_find(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return (int)index;
        }
    }
    return -1;
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

static StatusCode reg_reserve(Registry *registry, size_t needed) {
    Item *next;
    size_t capacity;
    if (needed <= registry->capacity) {
        return ST_OK;
    }
    capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    next = (Item *)realloc(registry->rows, capacity * sizeof(Item));
    if (next == NULL) {
        return ST_INTERNAL;
    }
    registry->rows = next;
    registry->capacity = capacity;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const Item *item) {
    StatusCode status;
    if (reg_find(registry, item->id) >= 0) {
        return ST_DUP;
    }
    status = reg_reserve(registry, registry->count + 1);
    if (status != ST_OK) {
        return status;
    }
    registry->rows[registry->count++] = *item;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const Item *item) {
    int at = reg_find(registry, item->id);
    if (at < 0) {
        return ST_NOT_FOUND;
    }
    registry->rows[at] = *item;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    int at = reg_find(registry, id);
    size_t index;
    if (at < 0) {
        return ST_NOT_FOUND;
    }
    index = (size_t)at;
    for (; index + 1 < registry->count; index++) {
        registry->rows[index] = registry->rows[index + 1];
    }
    registry->count--;
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const Item *items, size_t count) {
    StatusCode status = reg_reserve(registry, count);
    if (status != ST_OK) {
        return status;
    }
    if (count > 0) {
        memcpy(registry->rows, items, count * sizeof(Item));
    }
    registry->count = count;
    return ST_OK;
}

static int compare_ids(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    return strcmp(a->id, b->id);
}

Item *reg_list(const Registry *registry, size_t *count) {
    Item *items;
    *count = registry->count;
    if (registry->count == 0) {
        return NULL;
    }
    items = (Item *)malloc(registry->count * sizeof(Item));
    if (items == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(items, registry->rows, registry->count * sizeof(Item));
    qsort(items, registry->count, sizeof(Item), compare_ids);
    return items;
}

void reg_free_list(Item *items) {
    free(items);
}
