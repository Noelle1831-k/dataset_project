#include "app.h"

const int ATK[3] = {100, 110, 80};
const int DEF[3] = {100, 130, 120};
const char *TERRAIN_NAMES[3] = {"PLAIN", "HILL", "FOREST"};

int province_score(const Province *province) {
    int bonus = province->owner == 'P' ? 30 : 0;
    return 20 * province->value + 3 * province->garrison +
           4 * province->fort + bonus;
}

char owner_name(const char *token) {
    char upper[MAX_TOKEN];
    snprintf(upper, sizeof(upper), "%s", token);
    uppercase(upper);
    if (strcmp(upper, "P") == 0 || strcmp(upper, "PLAYER") == 0) {
        return 'P';
    }
    if (strcmp(upper, "E") == 0 || strcmp(upper, "ENEMY") == 0) {
        return 'E';
    }
    return '\0';
}

int terrain_index(const char *token) {
    char upper[MAX_TOKEN];
    snprintf(upper, sizeof(upper), "%s", token);
    uppercase(upper);
    for (int index = 0; index < 3; ++index) {
        if (strcmp(upper, TERRAIN_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

void make_province(Province *province, int pid) {
    province->pid = pid;
    province->owner = pid == 1 ? 'P' : 'E';
    province->terrain = (pid - 1) % 3;
    province->garrison = pid == 1 ? 10 : 4 + (pid * 7) % 9;
    province->fort = 0;
    province->value = 3 + (pid * 5) % 7;
}

void new_game(GameState *state, int n) {
    memset(state, 0, sizeof(GameState));
    state->n = n;
    state->gold = 800;
    state->manpower = 400;
    state->turns = 0;
    for (int pid = 1; pid <= n; ++pid) {
        make_province(&state->provinces[pid - 1], pid);
    }
}

int valid_id(const GameState *state, int pid) {
    return pid >= 1 && pid <= state->n;
}

Province *get_province(GameState *state, int pid) {
    if (!valid_id(state, pid)) {
        return NULL;
    }
    return &state->provinces[pid - 1];
}
