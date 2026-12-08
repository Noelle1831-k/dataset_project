#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

FileRecord *reg_find(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i)
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    return NULL;
}

StatusCode reg_add(Registry *reg, const FileRecord *record) {
    if (reg->count >= MAX_ACTIVE || reg_find(reg, record->id) != NULL) return ST_DUPLICATE;
    reg->items[reg->count] = *record;
    ++reg->count;
    ++reg->added_total;
    return ST_OK;
}

void reg_put(Registry *reg, const FileRecord *record) {
    FileRecord *existing = reg_find(reg, record->id);
    if (existing != NULL) *existing = *record;
    else reg_add(reg, record);
}

bool reg_remove(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            int j;
            for (j = i; j + 1 < reg->count; ++j) reg->items[j] = reg->items[j + 1];
            --reg->count;
            return true;
        }
    }
    return false;
}

int reg_active(const Registry *reg, FileRecord **out) {
    *out = (FileRecord *)reg->items;
    return reg->count;
}
