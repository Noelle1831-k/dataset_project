#include "common.h"

void srch_filter(const ArenaState *state, const char *kind, bool has_kind,
                 bool alive_only, const Tank **rows, int *count) {
    *count = 0;
    for (int index = 0; index < state->count; ++index) {
        const Tank *tank = &state->tanks[index];
        if (alive_only && !tank->alive) continue;
        if (has_kind && strcmp(tank->kind, kind) != 0) continue;
        rows[(*count)++] = tank;
    }
}

static bool before(const Tank *left, const Tank *right) {
    if (left->kills != right->kills) return left->kills > right->kills;
    if (left->score != right->score) return left->score > right->score;
    if (left->hp != right->hp) return left->hp > right->hp;
    return strcmp(left->id, right->id) < 0;
}

void srch_rank(const ArenaState *state, int64_t top, const Tank **rows, int *count) {
    *count = 0;
    for (int index = 0; index < state->count; ++index) rows[(*count)++] = &state->tanks[index];
    for (int index = 1; index < *count; ++index) {
        const Tank *key = rows[index];
        int slot = index;
        while (slot > 0 && before(key, rows[slot - 1])) {
            rows[slot] = rows[slot - 1];
            --slot;
        }
        rows[slot] = key;
    }
    if (top < *count) *count = (int)top;
}

int64_t srch_range(const Tank *left, const Tank *right) {
    return llabs(left->x - right->x) + llabs(left->y - right->y);
}
