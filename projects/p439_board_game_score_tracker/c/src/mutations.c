#include "app.h"

int mutations_init(State *state, const char *game, char **names, int count)
{
    int left = 0;
    if (!parser_name(game, 20)) {
        return E_ARG;
    }
    if (count < 2) {
        return E_ARG;
    }
    if (count > MAX_PLAYERS) {
        return E_TOO_MANY_PLAYERS;
    }
    while (left < count) {
        int right = left + 1;
        if (!parser_name(names[left], 16)) {
            return E_ARG;
        }
        while (right < count) {
            if (strcmp(names[left], names[right]) == 0) {
                return E_DUPLICATE_PLAYER;
            }
            right += 1;
        }
        left += 1;
    }
    store_reset(state, game, names, count);
    return E_OK;
}

int mutations_score(State *state, const char *name, int raw)
{
    int applied = raw;
    int index = 0;
    Player *player = NULL;
    Action action;
    if (!state->initialized) {
        return E_NOT_INITIALIZED;
    }
    index = store_find_player(state, name);
    if (index < 0) {
        return E_UNKNOWN_PLAYER;
    }
    player = &state->players[index];
    if (state->rule_enabled && raw >= state->threshold) {
        applied = raw + state->bonus;
    }
    action = history_score_action(index, player, state->turn);
    history_push(state, action);
    player->total += applied;
    player->plays += 1;
    player->last = applied;
    if (applied > player->best) {
        player->best = applied;
    }
    state->turn += 1;
    return E_OK;
}

int mutations_set_rule(State *state, int threshold, int bonus)
{
    Action action;
    if (!state->initialized) {
        return E_NOT_INITIALIZED;
    }
    action = history_rule_action(state);
    history_push(state, action);
    state->rule_enabled = true;
    state->threshold = threshold;
    state->bonus = bonus;
    return E_OK;
}

int mutations_clear_rule(State *state)
{
    Action action;
    if (!state->initialized) {
        return E_NOT_INITIALIZED;
    }
    action = history_rule_action(state);
    history_push(state, action);
    state->rule_enabled = false;
    state->threshold = 0;
    state->bonus = 0;
    return E_OK;
}
