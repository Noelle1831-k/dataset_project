#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

bool reg_is_full(const Registry *reg)
{
    return reg->count >= REG_CAP;
}

int reg_index(const Registry *reg, const char *tid)
{
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].tid, tid) == 0) {
            return i;
        }
    }
    return -1;
}

DomTask *reg_get(Registry *reg, const char *tid)
{
    int index = reg_index(reg, tid);
    if (index < 0) {
        return NULL;
    }
    return &reg->items[index];
}

bool reg_has(const Registry *reg, const char *tid)
{
    return reg_index(reg, tid) >= 0;
}

StatusCode reg_add(Registry *reg, const DomTask *task)
{
    if (reg->count >= REG_CAP) {
        return ST_STATE;
    }
    if (reg_index(reg, task->tid) >= 0) {
        return ST_DUP;
    }
    reg->items[reg->count] = *task;
    reg->count++;
    reg->inserted++;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *tid)
{
    int index = reg_index(reg, tid);
    int i;
    if (index < 0) {
        return false;
    }
    for (i = index; i + 1 < reg->count; i++) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->count--;
    reg->removed++;
    return true;
}

void reg_restore(Registry *reg, const char *tid, const DomTask *snapshot)
{
    int index = reg_index(reg, tid);
    if (index >= 0) {
        reg->items[index] = *snapshot;
        return;
    }
    if (reg->count >= REG_CAP) {
        return;
    }
    reg->items[reg->count] = *snapshot;
    reg->count++;
    reg->inserted++;
}
