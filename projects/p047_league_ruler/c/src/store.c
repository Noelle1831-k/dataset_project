#include "app.h"

Team *find_team(State *state, int team_id)
{
    int i;
    for (i = 0; i < state->team_count; ++i) {
        if (state->teams[i].team_id == team_id) {
            return &state->teams[i];
        }
    }
    return NULL;
}

const Team *find_team_const(const State *state, int team_id)
{
    int i;
    for (i = 0; i < state->team_count; ++i) {
        if (state->teams[i].team_id == team_id) {
            return &state->teams[i];
        }
    }
    return NULL;
}

Player *find_player(State *state, int player_id)
{
    int i;
    for (i = 0; i < state->player_count; ++i) {
        if (state->players[i].player_id == player_id) {
            return &state->players[i];
        }
    }
    return NULL;
}

void state_reset(State *state)
{
    state->wage_bill = 0;
    state->revenue = 0;
    state->goals = 0;
    state->matches = 0;
    state->team_count = 0;
    state->player_count = 0;
}

int team_goal_diff(const Team *team)
{
    return team->gf - team->ga;
}
