#include "app.h"

void world_init(World *state) {
    memset(state, 0, sizeof(World));
}

void world_reset(World *state, int width, int height) {
    world_init(state);
    state->w = width;
    state->h = height;
    state->initialized = 1;
}

int ensure_ready(const World *state) {
    if (!state->initialized) {
        return 0;
    }
    return 1;
}

int team_index(const char *team) {
    return strcmp(team, "A") == 0 ? 0 : 1;
}

void make_tank(Tank *tank, const char *id, const char *team, int x, int y,
               const char *type) {
    memset(tank, 0, sizeof(Tank));
    snprintf(tank->id, sizeof(tank->id), "%s", id);
    snprintf(tank->team, sizeof(tank->team), "%s", team);
    snprintf(tank->type, sizeof(tank->type), "%s", type);
    tank->x = x;
    tank->y = y;
    if (strcmp(type, "LT") == 0) {
        tank->maxhp = 60;
        tank->attack = 16;
        tank->armor = 2;
        tank->range = 6;
        tank->ammo = 4;
    } else if (strcmp(type, "MT") == 0) {
        tank->maxhp = 80;
        tank->attack = 20;
        tank->armor = 4;
        tank->range = 5;
        tank->ammo = 3;
    } else {
        tank->maxhp = 100;
        tank->attack = 26;
        tank->armor = 7;
        tank->range = 3;
        tank->ammo = 2;
    }
    tank->hp = tank->maxhp;
}

void add_tank(World *state, const Tank *tank) {
    if (state->tank_count < MAX_TANKS) {
        state->tanks[state->tank_count] = *tank;
        state->tank_count += 1;
    }
}

Tank *find_tank(World *state, const char *id) {
    int i = 0;
    while (i < state->tank_count) {
        if (strcmp(state->tanks[i].id, id) == 0) {
            return &state->tanks[i];
        }
        i += 1;
    }
    return NULL;
}

void remove_tank(World *state, const char *id) {
    int index = -1;
    for (int i = 0; i < state->tank_count; i += 1) {
        if (strcmp(state->tanks[i].id, id) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->tank_count; i += 1) {
        state->tanks[i] = state->tanks[i + 1];
    }
    state->tank_count -= 1;
}

void add_power(World *state, const Power *power) {
    if (state->power_count < MAX_POWERS) {
        state->powers[state->power_count] = *power;
        state->power_count += 1;
    }
}

Power *find_power(World *state, const char *id) {
    for (int i = 0; i < state->power_count; i += 1) {
        if (strcmp(state->powers[i].id, id) == 0) {
            return &state->powers[i];
        }
    }
    return NULL;
}

void remove_power(World *state, const char *id) {
    int index = -1;
    for (int i = 0; i < state->power_count; i += 1) {
        if (strcmp(state->powers[i].id, id) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->power_count; i += 1) {
        state->powers[i] = state->powers[i + 1];
    }
    state->power_count -= 1;
}

Tank *tank_at(World *state, int x, int y, const char *ignore_id) {
    for (int i = 0; i < state->tank_count; i += 1) {
        Tank *tank = &state->tanks[i];
        if (strcmp(tank->id, ignore_id) != 0 &&
            tank->x == x && tank->y == y) {
            return tank;
        }
    }
    return NULL;
}

Power *power_at(World *state, int x, int y) {
    for (int i = 0; i < state->power_count; i += 1) {
        Power *power = &state->powers[i];
        if (power->x == x && power->y == y) {
            return power;
        }
    }
    return NULL;
}

int team_alive(const World *state, const char *team) {
    int total = 0;
    for (int i = 0; i < state->tank_count; i += 1) {
        if (strcmp(state->tanks[i].team, team) == 0) {
            total += 1;
        }
    }
    return total;
}

int team_hp_total(const World *state) {
    int total = 0;
    for (int i = 0; i < state->tank_count; i += 1) {
        total += state->tanks[i].hp;
    }
    return total;
}
