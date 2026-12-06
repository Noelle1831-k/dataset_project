#include "app.h"

GameState new_state(void) {
    GameState state;
    memset(&state, 0, sizeof(state));
    state.level = 0;
    return state;
}

void state_reset(GameState *state, int level, int energy, int stealth) {
    memset(state, 0, sizeof(GameState));
    state->level = level;
    state->energy = energy;
    state->max_energy = energy;
    state->stealth = stealth;
    generate_enemies(state, level);
}

int rooms_for(int level) {
    return 5 * level;
}

void generate_enemies(GameState *state, int level) {
    int count = 4 + level;
    state->enemy_count = count;
    for (int index = 0; index < count; index += 1) {
        Enemy *enemy = &state->enemies[index];
        enemy->hp = 24 + ((index * 17 + level * 11) % 37);
        enemy->max_hp = enemy->hp;
        enemy->armor = (index * 5 + level * 3) % 7;
        enemy->threat = enemy->hp * 2 + enemy->armor * 3 + (index % 3) * level;
        enemy->id = index + 1;
        enemy->alive = 1;
    }
}

Enemy *find_enemy(GameState *state, int enemy_id) {
    for (int index = 0; index < state->enemy_count; index += 1) {
        if (state->enemies[index].id == enemy_id) {
            return &state->enemies[index];
        }
    }
    return NULL;
}

void collect_alive(const GameState *state, Enemy *out, int *count) {
    int found = 0;
    for (int index = 0; index < state->enemy_count; index += 1) {
        if (state->enemies[index].alive == 1) {
            out[found] = state->enemies[index];
            found += 1;
        }
    }
    *count = found;
}

void make_snapshot(const GameState *state, Snapshot *snap) {
    memset(snap, 0, sizeof(Snapshot));
    snap->level = state->level;
    snap->energy = state->energy;
    snap->max_energy = state->max_energy;
    snap->stealth = state->stealth;
    snap->position = state->position;
    snap->score = state->score;
    snap->tick = state->tick;
    snap->defeated = state->defeated;
    snap->down = state->down;
    snap->enemy_count = state->enemy_count;
    for (int index = 0; index < state->enemy_count; index += 1) {
        snap->enemies[index] = state->enemies[index];
    }
}

int weapon_damage(const char *name) {
    if (strcmp(name, "KATANA") == 0) {
        return 14;
    } else if (strcmp(name, "SHURIKEN") == 0) {
        return 8;
    } else if (strcmp(name, "STAFF") == 0) {
        return 11;
    }
    return -1;
}
