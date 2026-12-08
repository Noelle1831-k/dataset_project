#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

Plan *reg_find(Registry *reg, const char *id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->plans[index].id, id) == 0) {
            return &reg->plans[index];
        }
    }
    return NULL;
}

int reg_add(Registry *reg, const Plan *plan)
{
    if (reg->count >= MAX_PLANS || reg_find(reg, plan->id) != NULL) {
        return 0;
    }
    reg->plans[reg->count] = *plan;
    ++reg->count;
    return 1;
}

int reg_remove(Registry *reg, const char *id)
{
    int index;
    int move;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->plans[index].id, id) == 0) {
            for (move = index; move + 1 < reg->count; ++move) {
                reg->plans[move] = reg->plans[move + 1];
            }
            --reg->count;
            return 1;
        }
    }
    return 0;
}

Plan *reg_at(Registry *reg, int index)
{
    if (index < 0 || index >= reg->count) {
        return NULL;
    }
    return &reg->plans[index];
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

void reg_clear(Registry *reg)
{
    reg->count = 0;
}
