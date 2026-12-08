#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
    reg->next_id = 1;
}

Action *reg_add(Registry *reg, ActionKind kind, int64_t amount, int64_t turn)
{
    Action *slot;
    if (reg->count >= MAX_ACTIONS) {
        return NULL;
    }
    slot = &reg->items[reg->count];
    slot->id = reg->next_id;
    slot->kind = kind;
    slot->amount = amount;
    slot->turn = turn;
    slot->status = ACT_OK;
    reg->next_id++;
    reg->count++;
    return slot;
}

size_t reg_count(const Registry *reg)
{
    return reg->count;
}

size_t reg_active_count(const Registry *reg)
{
    size_t active = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].status == ACT_OK) {
            active++;
        }
    }
    return active;
}

const Action *reg_find(const Registry *reg, int64_t id)
{
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].id == id) {
            return &reg->items[index];
        }
    }
    return NULL;
}

int64_t reg_active_total(const Registry *reg)
{
    int64_t total = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].status == ACT_OK) {
            total += reg->items[index].amount;
        }
    }
    return total;
}

int reg_void_last(Registry *reg, size_t n)
{
    size_t found = 0;
    if (n == 0) {
        return -1;
    }
    for (size_t index = reg->count; index > 0; index--) {
        if (reg->items[index - 1].status == ACT_OK) {
            found++;
            if (found == n) {
                size_t cursor = index - 1;
                size_t voided = 0;
                while (voided < n && cursor < reg->count) {
                    if (reg->items[cursor].status == ACT_OK) {
                        reg->items[cursor].status = ACT_VOID;
                        voided++;
                    }
                    cursor++;
                }
                return (int)n;
            }
        }
    }
    return -1;
}
