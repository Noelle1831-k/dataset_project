#include "common.h"

static void bump(Registry *reg, const Entity *entity, int delta)
{
    if (entity->status == SC_OPEN) {
        reg->open_count += delta;
    }
    if (entity->status == SC_QUARANTINED) {
        reg->quarantined_count += delta;
    }
    if (entity->risk >= 800) {
        reg->critical_count += delta;
    }
}

void reg_init(Registry *reg)
{
    reg->count = 0;
    reg->open_count = 0;
    reg->quarantined_count = 0;
    reg->critical_count = 0;
}

int reg_index(const Registry *reg, const char *scan_id)
{
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].id, scan_id) == 0) {
            return i;
        }
    }
    return -1;
}

const Entity *reg_at(const Registry *reg, int index)
{
    if (index < 0 || index >= reg->count) {
        return NULL;
    }
    return &reg->items[index];
}

int reg_add(Registry *reg, const Entity *entity)
{
    if (reg_index(reg, entity->id) >= 0 || reg->count >= REG_CAP) {
        return 0;
    }
    reg->items[reg->count] = *entity;
    reg->count += 1;
    bump(reg, entity, 1);
    return 1;
}

int reg_replace(Registry *reg, int index, const Entity *entity)
{
    if (index < 0 || index >= reg->count) {
        return 0;
    }
    bump(reg, &reg->items[index], -1);
    reg->items[index] = *entity;
    bump(reg, entity, 1);
    return 1;
}

int reg_remove(Registry *reg, const char *scan_id, Entity *out)
{
    int index = reg_index(reg, scan_id);
    if (index < 0) {
        return 0;
    }
    *out = reg->items[index];
    bump(reg, &reg->items[index], -1);
    reg->count -= 1;
    if (index != reg->count) {
        reg->items[index] = reg->items[reg->count];
    }
    return 1;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}
