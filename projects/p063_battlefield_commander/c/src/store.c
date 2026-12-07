#include "app.h"

static const char *TERRAIN[SECTOR_COUNT] = {
    "PLAIN", "FOREST", "HILL", "PLAIN", "RIVER",
    "HILL", "FOREST", "PLAIN", "RIDGE"
};

void new_state(GameState *state) {
    memset(state, 0, sizeof(GameState));
    state->initialized = false;
    state->gold = 0;
    state->supply = 0;
    state->morale = 0;
    state->turn = 0;
    state->battles = 0;
    state->wins = 0;
    state->losses = 0;
    state->unit_count = 0;
    state->history_count = 0;
}

const char *terrain_of(int sector) {
    return TERRAIN[sector];
}

int terrain_factor(int sector, const char *kind) {
    const char *terrain = TERRAIN[sector];
    if (strcmp(terrain, "FOREST") == 0) {
        if (strcmp(kind, "INF") == 0) {
            return 110;
        }
        return strcmp(kind, "CAV") == 0 ? 70 : 80;
    }
    if (strcmp(terrain, "HILL") == 0) {
        if (strcmp(kind, "INF") == 0) {
            return 90;
        }
        return strcmp(kind, "CAV") == 0 ? 80 : 120;
    }
    if (strcmp(terrain, "RIVER") == 0) {
        if (strcmp(kind, "INF") == 0) {
            return 80;
        }
        return strcmp(kind, "CAV") == 0 ? 60 : 100;
    }
    if (strcmp(terrain, "RIDGE") == 0) {
        if (strcmp(kind, "INF") == 0) {
            return 100;
        }
        return strcmp(kind, "CAV") == 0 ? 70 : 110;
    }
    if (strcmp(kind, "INF") == 0) {
        return 100;
    }
    return strcmp(kind, "CAV") == 0 ? 120 : 90;
}

Unit *find_unit(GameState *state, const char *unit_id) {
    for (int i = 0; i < state->unit_count; ++i) {
        if (strcmp(state->units[i].id, unit_id) == 0) {
            return &state->units[i];
        }
    }
    return NULL;
}

bool unit_is_active(const Unit *unit) {
    return unit->active && unit->troops > 0;
}

long long unit_power(const Unit *unit) {
    long long base = (long long)unit->troops *
        ((long long)unit->attack * 2 + unit->defense);
    return base * terrain_factor(unit->sector, unit->kind) / 1000;
}

long long army_power(GameState *state, int sector) {
    long long total = 0;
    for (int i = 0; i < state->unit_count; ++i) {
        Unit *unit = &state->units[i];
        if (unit_is_active(unit) && unit->sector == sector) {
            total += unit_power(unit);
        }
    }
    return total * (50 + state->morale) / 100;
}
