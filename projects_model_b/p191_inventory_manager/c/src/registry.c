#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

void reg_clear(Registry *registry) {
    registry->count = 0;
}

static StatusCode reg_ensure(Registry *registry) {
    size_t next;
    DomItem *grown;
    if (registry->count < registry->capacity) {
        return ST_OK;
    }
    next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    grown = (DomItem *)realloc(registry->items, next * sizeof(DomItem));
    if (grown == NULL) {
        return ST_STATE;
    }
    registry->items = grown;
    registry->capacity = next;
    return ST_OK;
}

static size_t reg_lower_bound(const Registry *registry, const char *sku) {
    size_t low = 0;
    size_t high = registry->count;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        if (strcmp(registry->items[mid].sku, sku) < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

static StatusCode reg_insert(Registry *registry, const DomItem *item) {
    StatusCode status = reg_ensure(registry);
    size_t index;
    size_t move;
    if (status != ST_OK) {
        return status;
    }
    index = reg_lower_bound(registry, item->sku);
    for (move = registry->count; move > index; --move) {
        registry->items[move] = registry->items[move - 1];
    }
    registry->items[index] = *item;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const DomItem *item) {
    size_t index = reg_lower_bound(registry, item->sku);
    if (index < registry->count &&
        strcmp(registry->items[index].sku, item->sku) == 0) {
        return ST_DUP;
    }
    return reg_insert(registry, item);
}

DomItem *reg_find(Registry *registry, const char *sku) {
    size_t index = reg_lower_bound(registry, sku);
    if (index < registry->count &&
        strcmp(registry->items[index].sku, sku) == 0) {
        return &registry->items[index];
    }
    return NULL;
}

StatusCode reg_get(Registry *registry, const char *sku, DomItem **item) {
    DomItem *found = reg_find(registry, sku);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    *item = found;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const DomItem *item) {
    size_t index = reg_lower_bound(registry, item->sku);
    if (index < registry->count &&
        strcmp(registry->items[index].sku, item->sku) == 0) {
        registry->items[index] = *item;
        return ST_OK;
    }
    return reg_insert(registry, item);
}

void reg_remove(Registry *registry, const char *sku) {
    size_t index = reg_lower_bound(registry, sku);
    size_t move;
    if (index >= registry->count ||
        strcmp(registry->items[index].sku, sku) != 0) {
        return;
    }
    for (move = index; move + 1 < registry->count; ++move) {
        registry->items[move] = registry->items[move + 1];
    }
    registry->count -= 1;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_units(const Registry *registry) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        total += registry->items[index].stock;
    }
    return total;
}

int64_t reg_total_value(const Registry *registry) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        total += dom_value(&registry->items[index]);
    }
    return total;
}

int64_t reg_low_count(const Registry *registry) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        const DomItem *item = &registry->items[index];
        if (item->stock > 0 && item->stock <= item->reorder) {
            total += 1;
        }
    }
    return total;
}

int64_t reg_out_count(const Registry *registry) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (registry->items[index].stock == 0) {
            total += 1;
        }
    }
    return total;
}

const DomItem *reg_at(const Registry *registry, size_t index) {
    if (index >= registry->count) {
        return NULL;
    }
    return &registry->items[index];
}
