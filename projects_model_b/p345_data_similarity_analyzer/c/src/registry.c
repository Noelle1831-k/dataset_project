#include "common.h"
void reg_init(Registry *reg) {
    reg->count = 0;
}
int reg_find(const Registry *reg, const char *name) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].name, name) == 0) {
            return index;
        }
    }
    return -1;
}
bool reg_add(Registry *reg, const Dataset *dataset) {
    if (reg_find(reg, dataset->name) >= 0 || reg->count >= REG_MAX_ITEMS) {
        return false;
    }
    reg->items[reg->count] = *dataset;
    reg->count++;
    return true;
}
bool reg_update(Registry *reg, const Dataset *dataset) {
    int index = reg_find(reg, dataset->name);
    if (index < 0) {
        return false;
    }
    reg->items[index] = *dataset;
    return true;
}
bool reg_remove(Registry *reg, const char *name) {
    int index = reg_find(reg, name);
    if (index < 0) {
        return false;
    }
    for (int cursor = index; cursor + 1 < reg->count; cursor++) {
        reg->items[cursor] = reg->items[cursor + 1];
    }
    reg->count--;
    return true;
}
int reg_count(const Registry *reg) {
    return reg->count;
}
void reg_export(const Registry *reg, State *state) {
    state->count = reg->count;
    state->action[0] = '\0';
    for (int index = 0; index < reg->count; index++) {
        state->items[index] = reg->items[index];
    }
}
void reg_restore(Registry *reg, const State *state) {
    reg->count = state->count;
    for (int index = 0; index < state->count; index++) {
        reg->items[index] = state->items[index];
    }
}
int reg_sorted_indices(const Registry *reg, int *indices, int capacity) {
    int count = reg->count < capacity ? reg->count : capacity;
    for (int index = 0; index < count; index++) {
        indices[index] = index;
    }
    for (int index = 1; index < count; index++) {
        int key = indices[index];
        int cursor = index - 1;
        while (cursor >= 0 &&
               strcmp(reg->items[indices[cursor]].name, reg->items[key].name) > 0) {
            indices[cursor + 1] = indices[cursor];
            cursor--;
        }
        indices[cursor + 1] = key;
    }
    return count;
}
