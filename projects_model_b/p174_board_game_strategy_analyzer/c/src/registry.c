#include "common.h"
void reg_init(Registry *reg) {
    reg->count = 0;
}
const Strategy *reg_get(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) if (strcmp(reg->rows[i].id, id) == 0) return &reg->rows[i];
    return NULL;
}
int reg_put(Registry *reg, const Strategy *item) {
    const Strategy *found = reg_get(reg, item->id);
    if (found != NULL) {
        int index = (int)(found - reg->rows);
        reg->rows[index] = *item;
        return ST_OK;
    }
    if (reg->count >= REG_MAX) return ST_DOMAIN;
    reg->rows[reg->count++] = *item;
    return ST_OK;
}
int reg_del(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->rows[i].id, id) == 0) {
            reg->rows[i] = reg->rows[reg->count - 1];
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}
int reg_copy(const Registry *reg, Strategy *out) {
    int i;
    for (i = 0; i < reg->count; ++i) out[i] = reg->rows[i];
    return reg->count;
}
int reg_restore(Registry *reg, const Strategy *rows, int count) {
    int i;
    if (count > REG_MAX) return ST_DOMAIN;
    reg->count = count;
    for (i = 0; i < count; ++i) reg->rows[i] = rows[i];
    return ST_OK;
}
