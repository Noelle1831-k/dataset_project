#include "app.h"

int rank_compare(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->remaining != b->remaining) {
        return a->remaining > b->remaining ? -1 : 1;
    }
    if (a->used != b->used) {
        return a->used < b->used ? -1 : 1;
    }
    if (a->index == b->index) {
        return 0;
    }
    return a->index < b->index ? -1 : 1;
}

int ranked_players(const GameState *state, RankRow *rows) {
    for (int index = 0; index < state->count; index += 1) {
        rows[index].index = index;
        rows[index].remaining = state->players[index].remaining;
        rows[index].used = state->players[index].used;
        rows[index].turns = state->players[index].turns;
    }
    qsort(rows, (size_t)state->count, sizeof(RankRow), rank_compare);
    return state->count;
}

void cmd_rank(const GameState *state, char *out, size_t cap) {
    RankRow rows[MAX_PLAYERS];
    int count = ranked_players(state, rows);
    size_t used = (size_t)snprintf(out, cap, "RANK %d", count);
    for (int index = 0; index < count; index += 1) {
        if (used >= cap) {
            break;
        }
        int added = snprintf(out + used, cap - used, " %d %lld %lld", rows[index].index + 1,
                             rows[index].remaining, rows[index].used);
        if (added < 0) {
            break;
        }
        used += (size_t)added;
    }
}

int best_player(const GameState *state) {
    RankRow rows[MAX_PLAYERS];
    int count = ranked_players(state, rows);
    if (count == 0) {
        return 0;
    }
    return rows[0].index + 1;
}
