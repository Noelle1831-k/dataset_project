#include "app.h"

int store_find_player(const State *state, const char *name)
{
    int index = 0;
    while (index < state->player_count) {
        if (strcmp(state->players[index].name, name) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_total_score(const State *state)
{
    int index = 0;
    int total = 0;
    while (index < state->player_count) {
        total += state->players[index].total;
        index += 1;
    }
    return total;
}

void store_reset(State *state, const char *game, char **names, int count)
{
    int index = 0;
    snprintf(state->game, sizeof(state->game), "%s", game);
    state->player_count = count;
    while (index < count) {
        Player *player = &state->players[index];
        snprintf(player->name, sizeof(player->name), "%s", names[index]);
        player->total = 0;
        player->plays = 0;
        player->best = 0;
        player->last = 0;
        index += 1;
    }
    state->initialized = true;
    state->rule_enabled = false;
    state->threshold = 0;
    state->bonus = 0;
    state->turn = 0;
    state->history_count = 0;
}
