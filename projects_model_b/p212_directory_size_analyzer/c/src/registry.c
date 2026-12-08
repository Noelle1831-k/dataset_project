#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof *reg);
}

void reg_free(Registry *reg) {
    memset(reg, 0, sizeof *reg);
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

Entity *reg_find(Registry *reg, const char *id) {
    size_t i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_require(Registry *reg, const char *id, Entity **out, CliError *err) {
    Entity *entity = reg_find(reg, id);
    if (entity == NULL) {
        err_set(err, ST_NOT_FOUND, "unknown id %s", id);
        return false;
    }
    *out = entity;
    return true;
}

bool reg_add(Registry *reg, const Entity *entity, CliError *err) {
    if (reg_find(reg, entity->id) != NULL) {
        err_set(err, ST_EXISTS, "duplicate id %s", entity->id);
        return false;
    }
    if (reg->count >= MAX_ENTITIES) {
        err_set(err, ST_LIMIT, "registry is full");
        return false;
    }
    reg->items[reg->count] = *entity;
    reg->count += 1;
    reg->total += entity->bytes;
    return true;
}

bool reg_replace(Registry *reg, const Entity *entity, CliError *err) {
    Entity *slot = reg_find(reg, entity->id);
    if (slot == NULL) {
        err_set(err, ST_NOT_FOUND, "unknown id %s", entity->id);
        return false;
    }
    reg->total = reg->total - slot->bytes + entity->bytes;
    *slot = *entity;
    return true;
}

bool reg_remove(Registry *reg, const char *id, Entity *removed, CliError *err) {
    size_t index;
    bool found = false;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            found = true;
            break;
        }
    }
    if (!found) {
        err_set(err, ST_NOT_FOUND, "unknown id %s", id);
        return false;
    }
    *removed = reg->items[index];
    reg->total -= removed->bytes;
    if (index + 1 < reg->count) {
        memmove(&reg->items[index], &reg->items[index + 1],
                (reg->count - index - 1) * sizeof(Entity));
    }
    reg->count -= 1;
    return true;
}

Entity *reg_snapshot(const Registry *reg, size_t *out_n) {
    Entity *copy = NULL;
    *out_n = reg->count;
    if (reg->count == 0) {
        return NULL;
    }
    copy = (Entity *)malloc(reg->count * sizeof(Entity));
    if (copy == NULL) {
        *out_n = 0;
        return NULL;
    }
    memcpy(copy, reg->items, reg->count * sizeof(Entity));
    return copy;
}

void reg_restore(Registry *reg, const Entity *snapshot, size_t n) {
    if (n > 0 && snapshot != NULL) {
        memcpy(reg->items, snapshot, n * sizeof(Entity));
    }
    reg->count = n;
    reg->total = 0;
    for (size_t i = 0; i < n; ++i) {
        reg->total += reg->items[i].bytes;
    }
}

void reg_sorted(const Registry *reg, Entity **out, size_t *out_n) {
    Entity *rows;
    *out_n = reg->count;
    *out = NULL;
    if (reg->count == 0) {
        return;
    }
    rows = (Entity *)malloc(reg->count * sizeof(Entity));
    if (rows == NULL) {
        *out_n = 0;
        return;
    }
    memcpy(rows, reg->items, reg->count * sizeof(Entity));
    for (size_t i = 1; i < reg->count; ++i) {
        Entity key = rows[i];
        size_t j = i;
        while (j > 0 && strcmp(rows[j - 1].id, key.id) > 0) {
            rows[j] = rows[j - 1];
            j -= 1;
        }
        rows[j] = key;
    }
    *out = rows;
}

int64_t reg_total(const Registry *reg) {
    return reg->total;
}
