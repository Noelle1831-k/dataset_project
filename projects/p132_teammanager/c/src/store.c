#include "app.h"

void new_state(TeamState *state, int budget, int roster_limit) {
    int i;
    state->budget = budget;
    state->roster_limit = roster_limit;
    state->tick = 0;
    state->points = 0;
    state->wins = 0;
    state->draws = 0;
    state->losses = 0;
    state->matches = 0;
    state->player_count = 0;
    state->undo_count = 0;
    for (i = 0; i < MAX_PLAYERS; i += 1) {
        memset(&state->players[i], 0, sizeof(Player));
    }
}

Player *find_player(TeamState *state, const char *pid) {
    int i;
    for (i = 0; i < state->player_count; i += 1) {
        if (strcmp(state->players[i].id, pid) == 0) {
            return &state->players[i];
        }
    }
    return NULL;
}

const Player *find_player_const(const TeamState *state, const char *pid) {
    int i;
    for (i = 0; i < state->player_count; i += 1) {
        if (strcmp(state->players[i].id, pid) == 0) {
            return &state->players[i];
        }
    }
    return NULL;
}

void make_player(Player *out, const char *pid, const char *role, int skill, int salary) {
    memset(out, 0, sizeof(Player));
    strncpy(out->id, pid, MAX_ID);
    out->id[MAX_ID] = '\0';
    memset(out->role, 0, sizeof(out->role));
    strncpy(out->role, role, 3);
    out->role[3] = '\0';
    out->skill = skill;
    out->fatigue = 0;
    out->salary = salary;
}

int role_weight(const char *role) {
    if (strcmp(role, "gk") == 0) {
        return 1;
    }
    if (strcmp(role, "def") == 0) {
        return 2;
    }
    if (strcmp(role, "mid") == 0) {
        return 3;
    }
    if (strcmp(role, "fwd") == 0) {
        return 4;
    }
    return 1;
}

int player_power(const Player *player) {
    int fresh = 100 - player->fatigue;
    return (player->skill * role_weight(player->role) * fresh) / 100;
}

int team_power(const TeamState *state) {
    int total = 0;
    int i;
    for (i = 0; i < state->player_count; i += 1) {
        total += player_power(&state->players[i]);
    }
    return total;
}

int role_count(const TeamState *state, const char *role) {
    int count = 0;
    int i;
    for (i = 0; i < state->player_count; i += 1) {
        if (strcmp(state->players[i].role, role) == 0) {
            count += 1;
        }
    }
    return count;
}

void clone_state(const TeamState *state, Snapshot *snap) {
    int i;
    snap->budget = state->budget;
    snap->roster_limit = state->roster_limit;
    snap->tick = state->tick;
    snap->points = state->points;
    snap->wins = state->wins;
    snap->draws = state->draws;
    snap->losses = state->losses;
    snap->matches = state->matches;
    snap->player_count = state->player_count;
    for (i = 0; i < state->player_count; i += 1) {
        snap->players[i] = state->players[i];
    }
}
