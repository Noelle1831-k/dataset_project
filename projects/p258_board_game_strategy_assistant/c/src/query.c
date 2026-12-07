#include "app.h"

void query_all(const GameState *state, Player *out, int *count) {
    int i;
    *count = state->count;
    for (i = 0; i < state->count; i += 1) {
        out[i] = state->players[i];
    }
    sort_players(out, *count);
}

void query_score(const GameState *state, int minimum, Player *out, int *count) {
    int i;
    int found = 0;
    for (i = 0; i < state->count; i += 1) {
        if (state->players[i].score >= minimum) {
            out[found] = state->players[i];
            found += 1;
        }
    }
    *count = found;
    sort_players(out, found);
}

void query_top(const GameState *state, int amount, Player *out, int *count) {
    int i;
    int limit = amount;
    query_all(state, out, count);
    if (limit > *count) {
        limit = *count;
    }
    for (i = limit; i < *count; i += 1) {
        out[i].pid = 0;
    }
    *count = limit;
}

void format_row(const Player *player, char *buffer, size_t size) {
    snprintf(buffer, size, "P %d %d %d %d %d %d", player->pid, player->pos,
             player->energy, player->score, player->laps, player->moves);
}
