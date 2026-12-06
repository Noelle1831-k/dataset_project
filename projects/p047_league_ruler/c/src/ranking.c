#include "app.h"

static bool team_better(const Team *left, const Team *right)
{
    if (left->points != right->points) {
        return left->points > right->points;
    }
    if (team_goal_diff(left) != team_goal_diff(right)) {
        return team_goal_diff(left) > team_goal_diff(right);
    }
    if (left->gf != right->gf) {
        return left->gf > right->gf;
    }
    return left->team_id < right->team_id;
}

static bool player_better(const Player *left, const Player *right)
{
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    if (left->salary != right->salary) {
        return left->salary < right->salary;
    }
    return left->player_id < right->player_id;
}

int rank_teams(const State *state, Team *out)
{
    int i;
    int j;
    for (i = 0; i < state->team_count; ++i) {
        out[i] = state->teams[i];
    }
    for (i = 0; i < state->team_count; ++i) {
        int best = i;
        for (j = i + 1; j < state->team_count; ++j) {
            if (team_better(&out[j], &out[best])) {
                best = j;
            }
        }
        if (best != i) {
            Team temp = out[i];
            out[i] = out[best];
            out[best] = temp;
        }
    }
    return state->team_count;
}

int rank_players(const State *state, Player *out, int limit)
{
    int i;
    int j;
    int count = state->player_count;
    if (limit < 0) {
        return 0;
    }
    for (i = 0; i < count; ++i) {
        out[i] = state->players[i];
    }
    for (i = 1; i < count; ++i) {
        Player key = out[i];
        j = i - 1;
        while (j >= 0 && player_better(&key, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    if (count > limit) {
        count = limit;
    }
    return count;
}

const Team *leader(const State *state)
{
    const Team *best = NULL;
    int i;
    if (state->team_count == 0) {
        return NULL;
    }
    best = &state->teams[0];
    for (i = 1; i < state->team_count; ++i) {
        if (team_better(&state->teams[i], best)) {
            best = &state->teams[i];
        }
    }
    return best;
}
