#include "common.h"

void reg_init(RegState *reg) {
    memset(reg, 0, sizeof *reg);
    reg->count = 0;
}

int reg_count(const RegState *reg) {
    return reg->count;
}

int reg_find(const RegState *reg, const char *id) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

const Texture *reg_get(const RegState *reg, const char *id) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return NULL;
    }
    return &reg->items[index];
}

StatusCode reg_add(RegState *reg, const Texture *tex) {
    if (reg->count >= MAX_TEXTURES) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, tex->id) >= 0) {
        return ST_DUPLICATE;
    }
    reg->items[reg->count] = *tex;
    memcpy(reg->order[reg->count], tex->id, strlen(tex->id) + 1);
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_replace(RegState *reg, const Texture *tex) {
    int index = reg_find(reg, tex->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->items[index] = *tex;
    return ST_OK;
}

StatusCode reg_remove(RegState *reg, const char *id, Texture *out) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (out != NULL) {
        *out = reg->items[index];
    }
    for (int i = index; i < reg->count - 1; i += 1) {
        reg->items[i] = reg->items[i + 1];
        memcpy(reg->order[i], reg->order[i + 1], strlen(reg->order[i + 1]) + 1);
    }
    reg->count -= 1;
    return ST_OK;
}

int64_t reg_total(const RegState *reg, const char *field) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i += 1) {
        total += dom_value_of(&reg->items[i], field);
    }
    return total;
}
