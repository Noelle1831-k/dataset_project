#include "app.h"

MatchState state_new(void) {
    MatchState state;
    memset(&state, 0, sizeof(state));
    state.ready = false;
    state.total_ticks = 0;
    state.tick = 0;
    state.rng = 20261104;
    state.finished = false;
    return state;
}

void state_assign(MatchState *dst, const MatchState *src) {
    *dst = *src;
}

const char *team_side(const MatchState *state, const char *name) {
    if (!state->ready) {
        return NULL;
    }
    if (strcmp(name, state->home) == 0) {
        return "HOME";
    }
    if (strcmp(name, state->away) == 0) {
        return "AWAY";
    }
    return NULL;
}

const char *side_name(const MatchState *state, const char *side) {
    if (strcmp(side, "HOME") == 0) {
        return state->home;
    }
    return state->away;
}

const char *opponent(const char *side) {
    if (strcmp(side, "HOME") == 0) {
        return "AWAY";
    }
    return "HOME";
}

int roster_indices(MatchState *state, const char *side, int *out, int cap) {
    int count = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        if (strcmp(state->players[index].team, side) == 0 && count < cap) {
            out[count] = index;
            count += 1;
        }
    }
    return count;
}

int find_player_index(MatchState *state, const char *name) {
    for (int index = 0; index < state->player_count; index += 1) {
        if (strcmp(state->players[index].name, name) == 0) {
            return index;
        }
    }
    return -1;
}

int effective_power(int value, int stamina) {
    return (value * (60 + stamina)) / 100;
}

int team_attack(MatchState *state, const char *side) {
    int squad[MAX_ROSTER];
    int count = roster_indices(state, side, squad, MAX_ROSTER);
    if (count == 0) {
        return 60;
    }
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        Player *player = &state->players[squad[index]];
        total += effective_power(player->attack, player->stamina);
    }
    return total;
}

int team_defense(MatchState *state, const char *side) {
    int squad[MAX_ROSTER];
    int count = roster_indices(state, side, squad, MAX_ROSTER);
    if (count == 0) {
        return 60;
    }
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        Player *player = &state->players[squad[index]];
        total += effective_power(player->defense, player->stamina);
    }
    return total;
}

int scoring_player_index(MatchState *state, const char *side, int index) {
    int squad[MAX_ROSTER];
    int count = roster_indices(state, side, squad, MAX_ROSTER);
    if (count == 0) {
        return -1;
    }
    return squad[index % count];
}

int sport_points(const char *sport, int roll) {
    if (strcmp(sport, "SOCCER") == 0 || strcmp(sport, "HOCKEY") == 0) {
        return 1;
    }
    if (strcmp(sport, "BASKET") == 0) {
        if (roll % 7 == 0) {
            return 3;
        }
        return 2;
    }
    return clamp_int(roll % 4, 0, 3);
}
