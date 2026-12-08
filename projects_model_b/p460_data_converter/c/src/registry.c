#include "common.h"

Dataset *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

bool reg_add(Registry *reg, const Dataset *dataset) {
    if (reg->count >= MAX_DATASETS) return false;
    reg->items[reg->count] = *dataset;
    ++reg->count;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            const int tail = reg->count - i - 1;
            if (tail > 0) {
                memmove(&reg->items[i], &reg->items[i + 1],
                        (size_t)tail * sizeof(Dataset));
            }
            --reg->count;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_column_index(const Dataset *dataset, const char *name) {
    for (int i = 0; i < dataset->ncols; ++i) {
        if (strcmp(dataset->cols[i].name, name) == 0) return i;
    }
    return -1;
}
