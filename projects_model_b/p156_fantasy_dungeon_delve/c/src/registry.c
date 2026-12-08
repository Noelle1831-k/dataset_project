#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
    reg->count = 0;
}

int reg_find(const Registry *reg, const char *ident) {
    int index = 0;
    for (; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

int reg_add(Registry *reg, const char *ident, int depth, int64_t gold) {
    int index = 0;
    if (reg->count >= MAX_ENTITIES) {
        return -1;
    }
    index = reg->count;
    dom_dungeon_init(&reg->items[index], ident, depth, gold);
    reg->count += 1;
    return index;
}

int64_t reg_count(const Registry *reg) {
    return (int64_t)reg->count;
}

int64_t reg_sum_runs(const Registry *reg) {
    int index = 0;
    int64_t total = 0;
    for (; index < reg->count; index += 1) {
        total += reg->items[index].runs;
    }
    return total;
}

int64_t reg_sum_cleared(const Registry *reg) {
    int index = 0;
    int64_t total = 0;
    for (; index < reg->count; index += 1) {
        total += reg->items[index].total_cleared;
    }
    return total;
}

int reg_leader(const Registry *reg) {
    int index = 0;
    int best = -1;
    int64_t best_score = 0;
    for (; index < reg->count; index += 1) {
        const Dungeon *item = &reg->items[index];
        if (item->runs == 0) {
            continue;
        }
        if (best < 0) {
            best = index;
            best_score = item->last_score;
        } else if (item->last_score > best_score) {
            best = index;
            best_score = item->last_score;
        } else if (item->last_score == best_score &&
                   strcmp(item->ident, reg->items[best].ident) < 0) {
            best = index;
            best_score = item->last_score;
        }
    }
    return best;
}

int reg_scored(const Registry *reg, int *out, int cap) {
    int index = 0;
    int count = 0;
    for (; index < reg->count; index += 1) {
        if (reg->items[index].runs > 0 && count < cap) {
            out[count] = index;
            count += 1;
        }
    }
    return count;
}
