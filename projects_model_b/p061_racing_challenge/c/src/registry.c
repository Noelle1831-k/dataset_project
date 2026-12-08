#include "common.h"

static StatusCode reserve_items(Registry *reg, size_t need) {
    if (need <= reg->capacity) {
        return ST_OK;
    }
    size_t capacity = reg->capacity == 0 ? 8 : reg->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    Racer *items = realloc(reg->items, capacity * sizeof(Racer));
    if (items == NULL) {
        return ST_RANGE;
    }
    reg->items = items;
    reg->capacity = capacity;
    return ST_OK;
}

StatusCode reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    return ST_OK;
}

void reg_free(Registry *reg) {
    free(reg->items);
    memset(reg, 0, sizeof(*reg));
}

void reg_clear(Registry *reg) {
    reg->count = 0;
}

StatusCode reg_add(Registry *reg, const Racer *racer) {
    if (reg_get(reg, racer->id) != NULL) {
        return ST_DUPLICATE;
    }
    StatusCode status = reserve_items(reg, reg->count + 1);
    if (status != ST_OK) {
        return status;
    }
    reg->items[reg->count] = *racer;
    reg->count += 1;
    return ST_OK;
}

Racer *reg_get(Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_remove(Registry *reg, const char *id, Racer *removed) {
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            *removed = reg->items[i];
            memmove(&reg->items[i], &reg->items[i + 1],
                    (reg->count - i - 1) * sizeof(Racer));
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

size_t reg_active_count(const Registry *reg) {
    size_t total = 0;
    for (size_t i = 0; i < reg->count; ++i) {
        if (dom_is_active(&reg->items[i])) {
            total += 1;
        }
    }
    return total;
}

size_t reg_finished_count(const Registry *reg) {
    size_t total = 0;
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].status, "finished") == 0) {
            total += 1;
        }
    }
    return total;
}

StatusCode reg_snapshot(const Registry *reg, Racer **out, size_t *count) {
    *out = NULL;
    *count = reg->count;
    if (reg->count == 0) {
        return ST_OK;
    }
    Racer *copy = malloc(reg->count * sizeof(Racer));
    if (copy == NULL) {
        return ST_RANGE;
    }
    memcpy(copy, reg->items, reg->count * sizeof(Racer));
    *out = copy;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Racer *items, size_t count) {
    StatusCode status = reserve_items(reg, count);
    if (status != ST_OK) {
        return status;
    }
    if (count > 0) {
        memcpy(reg->items, items, count * sizeof(Racer));
    }
    reg->count = count;
    return ST_OK;
}
