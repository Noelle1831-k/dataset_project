#include "common.h"

static int reg_index_of(const Registry *reg, const char *sid)
{
    for (int i = 0; i < reg->used; i++) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            return i;
        }
    }
    return -1;
}

void reg_init(Registry *reg)
{
    reg->used = 0;
    reg->adds = 0;
    reg->updates = 0;
    reg->removes = 0;
}

bool reg_contains(const Registry *reg, const char *sid)
{
    return reg_index_of(reg, sid) >= 0;
}

const Summary *reg_find(const Registry *reg, const char *sid)
{
    int index = reg_index_of(reg, sid);
    if (index < 0) {
        return NULL;
    }
    return &reg->items[index];
}

bool reg_insert(Registry *reg, const Summary *summary)
{
    int index = reg_index_of(reg, summary->sid);
    if (index >= 0) {
        dom_copy_summary(&reg->items[index], summary);
        return false;
    }
    if (reg->used >= QS_REG_CAP) {
        return false;
    }
    dom_copy_summary(&reg->items[reg->used], summary);
    reg->used++;
    reg->adds++;
    return true;
}

bool reg_remove(Registry *reg, const char *sid)
{
    int index = reg_index_of(reg, sid);
    if (index < 0) {
        return false;
    }
    for (int i = index; i + 1 < reg->used; i++) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->used--;
    reg->removes++;
    return true;
}

int reg_count(const Registry *reg)
{
    return reg->used;
}

int reg_records(const Registry *reg, Summary *out, int cap)
{
    int count = 0;
    for (int i = 0; i < reg->used && count < cap; i++) {
        out[count] = reg->items[i];
        count++;
    }
    return count;
}
