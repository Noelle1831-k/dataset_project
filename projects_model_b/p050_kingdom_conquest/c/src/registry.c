#include "common.h"

void reg_start(Registry *reg, int64_t gold, int64_t food, int64_t wood,
               int64_t pop, int64_t land)
{
    dom_new_state(&reg->state, gold, food, wood, pop, land);
}

bool reg_initialized(const Registry *reg)
{
    return reg->state.inited;
}

bool reg_owns(const Registry *reg, int64_t tid)
{
    for (int i = 0; i < reg->state.owned_count; ++i) {
        if (reg->state.owned[i] == tid) {
            return true;
        }
    }
    return false;
}

void reg_annex(Registry *reg, int64_t tid, int64_t extra_land)
{
    if (!reg_owns(reg, tid) && reg->state.owned_count < WORLD_COUNT) {
        reg->state.owned[reg->state.owned_count++] = tid;
    }
    reg->state.land += extra_land;
}

int64_t reg_troops(const Registry *reg)
{
    return dom_troops(&reg->state);
}

int64_t reg_capacity(const Registry *reg)
{
    return dom_capacity(&reg->state);
}

void reg_bump(Registry *reg, const char *counter)
{
    if (strcmp(counter, "wins") == 0) {
        reg->state.wins += 1;
    } else if (strcmp(counter, "losses") == 0) {
        reg->state.losses += 1;
    } else if (strcmp(counter, "marches") == 0) {
        reg->state.marches += 1;
    } else if (strcmp(counter, "develops") == 0) {
        reg->state.develops += 1;
    } else if (strcmp(counter, "steps") == 0) {
        reg->state.steps += 1;
    } else if (strcmp(counter, "undos") == 0) {
        reg->state.undos += 1;
    }
}
