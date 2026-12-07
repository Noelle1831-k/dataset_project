#include "app.h"

const Player *player_at(const GameState *state, int player_id) {
    if (player_id < 1 || player_id > state->count) {
        return NULL;
    }
    return &state->players[player_id - 1];
}

static int paused_value(const GameState *state) {
    if (state->paused) {
        return 1;
    }
    return 0;
}

void cmd_status(const GameState *state, const History *history, char *out, size_t cap) {
    const Player *player = player_at(state, state->active + 1);
    if (player == NULL) {
        snprintf(out, cap, "ERR NO_PLAYER");
        return;
    }
    snprintf(out, cap, "STATUS %d %d %s %lld %d %lld %d", state->count,
             state->active + 1, player->name, player->remaining,
             paused_value(state), state->alerts, history->depth);
}
