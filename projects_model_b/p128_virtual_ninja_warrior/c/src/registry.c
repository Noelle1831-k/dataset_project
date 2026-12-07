#include "common.h"

static size_t reg_lower_bound(const Registry *reg, const char *id)
{
    size_t low = 0;
    size_t high = reg->count;

    while (low < high) {
        size_t mid = low + (high - low) / 2;
        int order = strcmp(reg->items[mid].id, id);
        if (order < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

void reg_init(Registry *reg)
{
    if (reg != NULL) {
        reg->count = 0;
    }
}

bool reg_add(Registry *reg, const Ninja *ninja)
{
    size_t index;
    size_t tail;

    if (reg == NULL || ninja == NULL || reg->count >= REG_CAP) {
        return false;
    }
    index = reg_lower_bound(reg, ninja->id);
    if (index < reg->count && strcmp(reg->items[index].id, ninja->id) == 0) {
        return false;
    }
    for (tail = reg->count; tail > index; tail--) {
        reg->items[tail] = reg->items[tail - 1];
    }
    reg->items[index] = *ninja;
    reg->count++;
    return true;
}

Ninja *reg_find(Registry *reg, const char *id)
{
    size_t index;

    if (reg == NULL || id == NULL) {
        return NULL;
    }
    index = reg_lower_bound(reg, id);
    if (index >= reg->count || strcmp(reg->items[index].id, id) != 0) {
        return NULL;
    }
    return &reg->items[index];
}

bool reg_remove(Registry *reg, const char *id)
{
    size_t index;
    size_t shift;

    if (reg == NULL || id == NULL) {
        return false;
    }
    index = reg_lower_bound(reg, id);
    if (index >= reg->count || strcmp(reg->items[index].id, id) != 0) {
        return false;
    }
    for (shift = index; shift + 1 < reg->count; shift++) {
        reg->items[shift] = reg->items[shift + 1];
    }
    reg->count--;
    return true;
}

void reg_put(Registry *reg, const Ninja *ninja)
{
    size_t index;

    if (reg == NULL || ninja == NULL) {
        return;
    }
    index = reg_lower_bound(reg, ninja->id);
    if (index < reg->count && strcmp(reg->items[index].id, ninja->id) == 0) {
        reg->items[index] = *ninja;
    } else {
        reg_add(reg, ninja);
    }
}

size_t reg_snapshot(const Registry *reg, const Ninja **snapshot, size_t capacity)
{
    size_t count;
    size_t i;

    if (reg == NULL || snapshot == NULL) {
        return 0;
    }
    count = reg->count < capacity ? reg->count : capacity;
    for (i = 0; i < count; i++) {
        snapshot[i] = &reg->items[i];
    }
    return count;
}

void reg_counts(const Registry *reg, size_t *active, size_t *down)
{
    size_t i;
    size_t live = 0;

    if (active != NULL) {
        *active = 0;
    }
    if (down != NULL) {
        *down = 0;
    }
    if (reg == NULL) {
        return;
    }
    for (i = 0; i < reg->count; i++) {
        if (reg->items[i].state == NINJA_ACTIVE) {
            live++;
        }
    }
    if (active != NULL) {
        *active = live;
    }
    if (down != NULL) {
        *down = reg->count - live;
    }
}
