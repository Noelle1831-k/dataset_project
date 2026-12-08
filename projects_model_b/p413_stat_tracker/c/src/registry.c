#include "common.h"

void reg_init(Registry *reg)
{
    reg->count = 0;
}

Player *reg_find(Registry *reg, const char *pid)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

bool reg_add(Registry *reg, const Player *player)
{
    if (reg->count >= MAX_PLAYERS || reg_find(reg, player->pid) != NULL) {
        return false;
    }
    reg->items[reg->count] = *player;
    reg->count += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *pid)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            int cursor;
            for (cursor = index + 1; cursor < reg->count; ++cursor) {
                reg->items[cursor - 1] = reg->items[cursor];
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *reg, Snapshot *snapshot)
{
    snapshot->count = reg->count;
    if (reg->count > 0) {
        memcpy(snapshot->items, reg->items,
               sizeof(Player) * (size_t)reg->count);
    }
}

void reg_restore(Registry *reg, const Snapshot *snapshot)
{
    reg->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(reg->items, snapshot->items,
               sizeof(Player) * (size_t)snapshot->count);
    }
}
