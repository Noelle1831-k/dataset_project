#include "app.h"

int better(const Player *left, const Player *right) {
    int left_power = player_power(left);
    int right_power = player_power(right);
    if (left_power != right_power) {
        return left_power > right_power;
    }
    if (left->skill != right->skill) {
        return left->skill > right->skill;
    }
    return strcmp(left->id, right->id) < 0;
}

int select_top(const Player *players, int player_count, int limit, Player *picked) {
    Player pool[MAX_PLAYERS];
    Player held;
    int want;
    int slot;
    int idx;
    int best;
    int i;
    for (i = 0; i < player_count; i += 1) {
        pool[i] = players[i];
    }
    want = limit < player_count ? limit : player_count;
    for (slot = 0; slot < want; slot += 1) {
        best = slot;
        for (idx = slot + 1; idx < player_count; idx += 1) {
            if (better(&pool[idx], &pool[best])) {
                best = idx;
            }
        }
        if (best != slot) {
            held = pool[slot];
            pool[slot] = pool[best];
            pool[best] = held;
        }
        picked[slot] = pool[slot];
    }
    return want;
}

void ranking_view(const TeamState *state, int limit, Out *out) {
    Player rows[MAX_PLAYERS];
    int used = select_top(state->players, state->player_count, limit, rows);
    int pos;
    for (pos = 0; pos < used; pos += 1) {
        out_pushf(out, "RANK %d %s %d", pos + 1, rows[pos].id,
                  player_power(&rows[pos]));
    }
    out_pushf(out, "END %d", used);
}
